#include "tests/test.hpp"
#include "algo/poly/ntt.hpp"

// 平方暴力卷积
Poly slow_convolve(const Poly& a, const Poly& b)
{
  if (a.empty() || b.empty()) return {};
  Poly c(a.size() + b.size() - 1);
  for (int i = 0; i < ssize(a); ++i)
    for (int j = 0; j < ssize(b); ++j) c[i + j] = (c[i + j] + (int)a[i] * b[j]) % mod;
  return c;
}

void test()
{
  CHECK(qpow(2, 10) == 1024 && qpow(5, 0) == 1 && qpow(2) == (mod + 1) / 2);
  CHECK(convolve({1, 2, 3}, {4, 5}) == Poly{4, 13, 22, 15});
  CHECK(convolve({3}, {4}) == Poly{12});
  CHECK(convolve({}, {1, 2}).empty() && convolve({1}, {}).empty());
  CHECK(convolve(Poly(9, 0), Poly(8, 5)) == Poly(16, 0));

  // 每种长度正逆往返，数取最大值。结果必须小于 mod。
  for (int n = 1; n <= 1 << 17; n *= 2)
  {
    Poly a(n, mod - 1), b = a;
    ntt(b);
    // 常数列的点值只有 x = 1 处不为零，它排在最前面。
    CHECK(b[0] == (mod - 1) * n % mod && count(b.begin(), b.end(), 0) == n - 1);
    intt(b);
    CHECK(a == b);
  }
  // 全 1 相乘，第 i 项是 i + 1。
  {
    int n = 100000;
    Poly c = convolve(Poly(n, 1), Poly(n, 1));
    for (int i = 0; i < ssize(c); ++i) CHECK((int)c[i] == min(i + 1, 2 * n - 1 - i));
  }

  stress("poly_ntt",
         [](mt19937_64& rng)
         {
           // 有时全取最大值，有时全相同，有时大部分是 0。
           auto make = [&](int n)
           {
             Poly a(n);
             int t = rnd(rng, 0, 4), v = rnd(rng, 0, mod - 1);
             for (u32& x : a)
             {
               x = t == 0 ? mod - 1 : t == 1 ? v : rng() % mod;
               if (t == 2 && rng() % 4) x = 0;
             }
             return a;
           };
           int lim = rnd(rng, 0, 1) ? 8 : 80;
           Poly a = make(rnd(rng, 0, lim)), b = make(rnd(rng, 0, lim));
           record_case(a, b);
           CHECK(convolve(a, b) == slow_convolve(a, b));

           // 正变换的每个点值都要对得上暴力代入，次序可以不同。
           int n = 1 << rnd(rng, 0, 6);
           Poly f = make(n), g = f, h;
           for (int i = 0, w = qpow(3, (mod - 1) / n), x = 1; i < n; ++i, x = x * w % mod)
           {
             int s = 0;
             for (int j = n - 1; j >= 0; --j) s = (s * x + f[j]) % mod;
             h.push_back(s);
           }
           ntt(g);
           Poly o = g;
           sort(o.begin(), o.end()), sort(h.begin(), h.end());
           CHECK(o == h);
           intt(g);
           CHECK(f == g);

           // 点值相加、相乘后还原，等于循环卷积。
           Poly p = make(n), q = p;
           Poly z = slow_convolve(f, p), r(n);
           for (int i = 0; i < ssize(z); ++i) r[i % n] = (r[i % n] + z[i]) % mod;
           for (int i = 0; i < n; ++i) r[i] = (r[i] + f[i]) % mod;
           ntt(g), ntt(q);
           for (int i = 0; i < n; ++i) g[i] = ((int)g[i] * q[i] + g[i]) % mod;
           intt(g);
           CHECK(g == r);
         });
}
