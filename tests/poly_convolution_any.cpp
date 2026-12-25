#include "tests/test.hpp"
#include "algo/poly/convolution_any.hpp"

// 平方暴力。M = 0 时不取模
vector<int> slow_convolve_any(const vector<int>& a, const vector<int>& b, int M)
{
  if (a.empty() || b.empty()) return {};
  vector<i128> c(a.size() + b.size() - 1);
  for (int i = 0; i < ssize(a); ++i)
    for (int j = 0; j < ssize(b); ++j) c[i + j] += (i128)a[i] * b[j];
  if (M)
    for (i128& x : c) x = (x % M + M) % M;
  return {c.begin(), c.end()};
}

// 检查 c 是不是 a 与 b 的卷积：在 x 处的值应当相乘，都对 P 取模。
bool same_value(const vector<int>& a, const vector<int>& b, const vector<int>& c, int x,
                int P)
{
  auto at = [&](const vector<int>& f)
  {
    i128 r = 0;
    for (int i = ssize(f) - 1; i >= 0; --i) r = (r * x + f[i]) % P;
    return r;
  };
  return ssize(c) == ssize(a) + ssize(b) - 1 && (at(a) * at(b) - at(c)) % P == 0;
}

void test()
{
  using V = vector<int>;
  const int P = 1000000007;
  CHECK(convolve_any({1, 2, 3}, {4, 5}) == V{4, 13, 22, 15});
  CHECK(convolve_any({1, 2, 3}, {4, 5}, 7) == V{4, 6, 1, 1});
  CHECK(convolve_any({-3}, {4}) == V{-12});
  CHECK(convolve_any({5}, {6}, 1000) == V{30});
  CHECK(convolve_any({}, {1, 2}).empty() && convolve_any({1}, {}, P).empty());
  CHECK(convolve_any(V(9, 0), V(8, 5), P) == V(16, 0));
  CHECK(convolve_any({0, 0}, {0}, 1) == V(2, 0));
  // 接近 long long 的上下界。
  CHECK(convolve_any(V(9, 1000000000), {1000000000}) == V(9, 1000000000000000000));
  CHECK(convolve_any(V(9, 1000000000), V(9, -1000000000))[8] == -9000000000000000000);

  // 大长度、系数全相同，第 i 项是 min(i + 1, 2n - 1 - i) · v²。
  int n = 100000;
  for (int M : {P, 1999999973LL, 2000000000LL, 2LL})
    for (int v : {1LL, M / 2, M - 1})
    {
      V c = convolve_any(V(n, v), V(n, v), M);
      for (int i = 0; i < ssize(c); ++i)
        CHECK(c[i] == v * v % M * min(i + 1, 2 * n - 1 - i) % M);
    }
  // 不取模，正负抵消：全是 v 乘上 v、-v 交替。
  {
    const int v = 1000000000;
    V b(n);
    for (int i = 0; i < n; ++i) b[i] = i % 2 ? -v : v;
    V c = convolve_any(V(n, v), b);
    for (int i = 0; i < n; ++i)
    {
      CHECK(c[i] == (i % 2 ? 0 : v * v));
      if (i + 1 < n) CHECK(c[n + i] == (i % 2 ? 0 : -v * v));
    }
  }
  {
    const int v = 9000000;
    V c = convolve_any(V(n, v), V(n, v));
    for (int i = 0; i < ssize(c); ++i) CHECK(c[i] == v * v * min(i + 1, 2 * n - 1 - i));
  }

  // 大长度、一般数据，用代入求值检查。两边长度差很多也要对。
  for (int M : {P, 1999999973LL, 1999999999LL})
  {
    mt19937_64 rng(M);
    for (int m : {1LL, 3LL, 65536LL, 100000LL})
      for (int t = 0; t < 3; ++t)
      {
        V a(n), b(m);
        for (int i = 0; i < n; ++i)
          a[i] = t == 0 ? rng() % M : t == 1 ? i % 2 * (M - 1) : i;
        for (int i = 0; i < m; ++i)
          b[i] = t == 0 ? rng() % M : t == 1 ? M / 2 : M - 1 - i;
        V c = convolve_any(a, b, M);
        CHECK(same_value(a, b, c, rng() % M, M));
        CHECK(*ranges::min_element(c) >= 0 && *ranges::max_element(c) < M);
      }
  }
  // 不取模、长度大、正负号每 per 个换一次，答案都不超过 4×10¹⁸。
  for (int per : {1, 2, 4})
  {
    V a(n, 1000000000), b(n);
    for (int i = 0; i < n; ++i) b[i] = i / per % 2 ? -a[i] : a[i];
    V c = convolve_any(a, b);
    CHECK(same_value(a, b, c, 123456789, P) &&
          same_value(a, b, c, 987654321, 1999999973));
  }

  stress("poly_convolution_any",
         [](mt19937_64& rng)
         {
           int lim = rnd(rng, 0, 1) ? 8 : 80;
           int x = rnd(rng, 0, lim), y = rnd(rng, 0, lim);
           // 有时全取最大值，有时全相同，有时大部分是 0。
           auto make = [&](int n, int l, int r)
           {
             V a(n);
             int t = rnd(rng, 0, 4), v = rnd(rng, l, r);
             for (int& x : a)
             {
               x = t == 0 ? r : t == 1 ? v : l + (int)(rng() % (r - l + 1));
               if (t == 2 && rng() % 4) x = 0;
             }
             return a;
           };
           int t = rnd(rng, 0, 3), M = rnd(rng, 1, t == 0 ? 20 : 2000000000);
           if (t == 1) M = P;
           if (t == 2) M = 1LL << rnd(rng, 0, 30);
           V a = make(x, 0, M - 1), b = make(y, 0, M - 1);
           record_case(M, a, b);
           CHECK(convolve_any(a, b, M) == slow_convolve_any(a, b, M));

           // 不取模：一边很大，另一边限制到答案不超过 9×10¹⁸。
           int A = rnd(rng, 0, 1) ? 1000000000 : 30,
               B = min(1000000000LL, 9000000000000000000 / A / 80);
           a = make(x, -A, A), b = make(y, -B, B);
           record_case(a, b);
           CHECK(convolve_any(a, b) == slow_convolve_any(a, b, 0));
         });
}
