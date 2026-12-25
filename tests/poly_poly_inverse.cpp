#include "tests/test.hpp"
#include "algo/poly/ntt.hpp"
#include "algo/poly/poly_inverse.hpp"

// 平方暴力：逐项解 f 乘 g 的第 i 项等于 0
Poly slow_poly_inverse(const Poly& f)
{
  if (f.empty() || !f[0]) return {};
  int n = f.size(), c = qpow(f[0]);
  Poly g(n);
  g[0] = c;
  for (int i = 1; i < n; ++i)
  {
    int s = 0;
    for (int j = 1; j <= i; ++j) s = (s + (int)f[j] * g[i - j]) % mod;
    g[i] = (mod - s) * c % mod;
  }
  return g;
}

void test()
{
  CHECK(poly_inverse({}).empty());
  CHECK(poly_inverse({0}).empty() && poly_inverse({0, 1, 2}).empty());
  CHECK(poly_inverse({1}) == Poly{1});
  CHECK(poly_inverse({2}) == Poly{(mod + 1) / 2});
  CHECK(poly_inverse({1, mod - 1, 0, 0}) == Poly{1, 1, 1, 1});
  CHECK(poly_inverse({1, 1, 0}) == Poly{1, mod - 1, 1});
  // 全相同：c 乘 (1 + x + ... ) 的逆是 (1 - x) 除以 c
  for (int n : {2, 3, 5, 64, 1000})
  {
    int c = 7;
    Poly g = poly_inverse(Poly(n, c)), want(n);
    want[0] = qpow(c), want[1] = mod - want[0];
    CHECK(g == want);
  }
  // 大长度：用乘法验证前 n 项是 1, 0, 0, ...
  for (int n : {1 << 17, (1 << 17) + 3, 100000})
  {
    mt19937_64 rng(n);
    Poly f(n);
    for (u32& x : f) x = rng() % mod;
    f[0] = mod - 1;
    Poly p = convolve(f, poly_inverse(f));
    p.resize(n);
    Poly want(n);
    want[0] = 1;
    CHECK(p == want);
  }

  // f 只有前 4 项时，逆可以线性递推，不经过 NTT。再求一次逆应当回到 f
  for (int n : {1 << 17, 500000})
  {
    Poly f(n), g(n);
    f[0] = mod - 2, f[1] = mod - 1, f[2] = 123456789, f[3] = mod - 7;
    int c = qpow(f[0]);
    g[0] = c;
    for (int i = 1; i < n; ++i)
    {
      int s = 0;
      for (int j = 1; j <= min(i, (int)3); ++j) s += (int)f[j] * g[i - j] % mod;
      g[i] = (3 * mod - s) % mod * c % mod;
    }
    CHECK(poly_inverse(f) == g);
    CHECK(poly_inverse(g) == f);
  }

  stress("poly_poly_inverse",
         [](mt19937_64& rng)
         {
           int n = rnd(rng, 0, rnd(rng, 0, 1) ? 10 : 300), t = rnd(rng, 0, 4);
           Poly f(n);
           for (u32& x : f) x = t == 0 ? mod - 1 : t == 1 ? 1 : rng() % mod;
           // 大部分系数是 0，只有常数项一定不是
           if (t == 2)
             for (int i = 0; i < n; ++i)
               if (rng() % 8) f[i] = !i;
           // 偶尔让常数项为 0，此时没有逆
           if (n && rnd(rng, 0, 9) == 0) f[0] = 0;
           record_case(f);
           CHECK(poly_inverse(f) == slow_poly_inverse(f));
         });
}
