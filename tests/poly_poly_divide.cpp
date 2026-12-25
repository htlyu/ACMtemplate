#include "tests/test.hpp"
#include "algo/poly/ntt.hpp"
#include "algo/poly/poly_inverse.hpp"
#include "algo/poly/poly_divide.hpp"

// 平方暴力：列竖式，从高位往低位逐项除
pair<Poly, Poly> slow_poly_divide(Poly a, Poly b)
{
  while (!b.back()) b.pop_back();
  int n = a.size(), m = b.size(), c = qpow(b.back());
  if (n < m) return {{}, a};
  Poly q(n - m + 1);
  for (int i = n - m; i >= 0; --i)
  {
    q[i] = a[i + m - 1] * c % mod;
    for (int j = 0; j < m; ++j) a[i + j] = (a[i + j] + (mod - (int)q[i]) * b[j]) % mod;
  }
  a.resize(m - 1);
  return {q, a};
}

// 大长度用乘法验证 b · q + r = a，并且长度符合约定
void check_poly_divide(const Poly& a, const Poly& b)
{
  auto [q, r] = poly_divide(a, b);
  CHECK(q.size() == a.size() - b.size() + 1 && r.size() == b.size() - 1);
  Poly c = convolve(b, q);
  for (int i = 0; i < r.size(); ++i) c[i] = (c[i] + r[i]) % mod;
  CHECK(c == a);
}

void test()
{
  using Res = pair<Poly, Poly>;
  // (x³ + 2x + 5) ÷ (x² + 1)：商 x，余 x + 5
  CHECK(poly_divide({5, 2, 0, 1}, {1, 0, 1}) == Res{{0, 1}, {5, 1}});
  // 被除数为空、比除数短
  CHECK(poly_divide({}, {3}) == Res{});
  CHECK(poly_divide({}, {3, 1}) == Res{});
  CHECK(poly_divide({4, 5}, {1, 2, 3}) == Res{{}, {4, 5}});
  // 除以常数，没有余数
  CHECK(poly_divide({6}, {2}) == Res{{3}, {}});
  CHECK(poly_divide({6, 0, 4}, {2}) == Res{{3, 0, 2}, {}});
  // 除数高位的 0 自动去掉，被除数高位的 0 留在商里
  CHECK(poly_divide({6, 4}, {2, 0, 0}) == Res{{3, 2}, {}});
  CHECK(poly_divide({5, 2, 0, 1, 0}, {1, 0, 1, 0}) == Res{{0, 1, 0}, {5, 1}});
  // 自己除自己
  CHECK(poly_divide({1, 2, 3}, {1, 2, 3}) == Res{{1}, {0, 0}});
  // 被除数全 0
  CHECK(poly_divide(Poly(5), {1, 1}) == Res{Poly(4), Poly(1)});

  mt19937_64 rng(7);
  // 全是 mod - 1 或随机。长度取在分段大小变化的边界上
  for (int n : {1023, 1024, 1025, 65536, 65537, 1 << 18, 300000})
    for (int m : {(int)1, (int)2, n / 50, n / 2, n / 2 + 1, n - 1, n})
    {
      Poly a(n), b(m);
      for (u32& x : a) x = rng() % mod;
      for (u32& x : b) x = rng() % (mod - 1) + 1;
      check_poly_divide(a, b);
      if (n < 2000) check_poly_divide(Poly(n, mod - 1), Poly(m, mod - 1));
    }

  // 小长度全部试一遍，包括除数比被除数长
  for (int n = 0; n <= 70; ++n)
    for (int m = 1; m <= n + 2; ++m)
    {
      Poly a(n), b(m);
      for (u32& x : a) x = rng() % mod;
      for (u32& x : b) x = rng() % mod;
      b[m - 1] = rng() % (mod - 1) + 1;
      CHECK(poly_divide(a, b) == slow_poly_divide(a, b));
    }

  // 商和除数每隔 s 项才有一个 mod - 1，点值几乎都接近 mod - 1，
  // 两边又各占 16 段左右，专门试累加 16 个乘积会不会溢出
  for (int s : {32, 1024})
    for (int m = 16 * s - 1; m <= 16 * s + 2; ++m)
      for (int d : {s, 2 * s})
      {
        Poly b(m), q(32 * s + 1 - m), r(m - 1);
        for (int i = m - 1; i >= 0; i -= d) b[i] = mod - 1;
        for (int i = q.size() - 1; i >= 0; i -= s) q[i] = mod - 1;
        for (u32& x : r) x = rng() % mod;
        Poly a = convolve(b, q);
        for (int i = 0; i < m - 1; ++i) a[i] = (a[i] + r[i]) % mod;
        CHECK(poly_divide(a, b) == pair(q, r));
      }

  stress("poly_poly_divide",
         [](mt19937_64& rng)
         {
           int big = rnd(rng, 0, 1) ? 10 : 300;
           if (rnd(rng, 0, 19) == 0) big = 1500;
           int n = rnd(rng, 0, big), m = rnd(rng, 1, big);
           auto gen = [&](int len)
           {
             int t = rnd(rng, 0, 3);
             Poly f(len);
             for (u32& x : f)
               x = t == 0 ? mod - 1 : t == 1 ? rng() % 8 == 0 : rng() % mod;
             return f;
           };
           Poly a = gen(n), b = gen(m);
           // 除数不能全 0。偶尔在高位留几个 0
           b[rnd(rng, 0, 4) ? m - 1 : rnd(rng, 0, m - 1)] = rnd(rng, 1, mod - 1);
           // 有时造成刚好整除
           if (rnd(rng, 0, 4) == 0) a = convolve(a, b);
           record_case(a, b);
           CHECK(poly_divide(a, b) == slow_poly_divide(a, b));
         });
}
