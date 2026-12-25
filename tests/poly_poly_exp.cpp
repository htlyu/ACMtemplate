#include "tests/test.hpp"
#include "algo/poly/ntt.hpp"
#include "algo/poly/poly_inverse.hpp"
#include "algo/poly/poly_exp.hpp"

// 平方暴力：由 i · h[i] = Σ j · f[j] · h[i-j] 逐项算出 h
Poly slow_poly_exp(const Poly& f)
{
  int n = f.size();
  Poly h(n);
  for (int i = 0; i < n; ++i)
  {
    int s = 0;
    for (int j = 1; j <= i; ++j) s = (s + (int)f[j] * h[i - j] % mod * j) % mod;
    h[i] = i ? s * qpow(i) % mod : 1;
  }
  return h;
}

// 按定义算，不用求导公式：exp(f) = 1 + f + f²/2! + f³/3! + ...
Poly define_poly_exp(const Poly& f)
{
  int n = f.size();
  Poly h(n), p(n);
  if (n) h[0] = p[0] = 1;
  for (int k = 1; k < n; ++k)
  {
    // p 变成 f 的 k 次方除以 k 的阶乘
    Poly t(n);
    for (int i = 0; i < n; ++i)
      for (int j = 0; i + j < n; ++j) t[i + j] = (t[i + j] + (int)p[i] * f[j]) % mod;
    int c = qpow(k);
    for (int i = 0; i < n; ++i) p[i] = t[i] * c % mod, h[i] = (h[i] + p[i]) % mod;
  }
  return h;
}

void test()
{
  CHECK(poly_exp({}).empty());
  CHECK(poly_exp({0}) == Poly{1});
  CHECK(poly_exp({0, 7}) == Poly{1, 7});
  CHECK(poly_exp({0, 0, 0, 0, 0}) == Poly{1, 0, 0, 0, 0});
  // 常数项会被当成 0
  CHECK(poly_exp({5, 6, 9}) == poly_exp({0, 6, 9}));
  // 每种长度都试一遍，块长在 2 的幂处变化。f 全是 mod-1 时，
  // 设 h = exp(f)，(1 - x)² · Dh = -x · h，D 是第 i 项乘 i
  for (int n = 3; n <= 1100; ++n)
  {
    Poly h = poly_exp(Poly(n, mod - 1));
    CHECK((int)h.size() == n && h[0] == 1 && h[1] == mod - 1);
    for (int i = 2; i < n; ++i)
      CHECK((h[i] * i + h[i - 2] * (i - 2) + h[i - 1]) % mod ==
            2 * h[i - 1] * (i - 1) % mod);
  }
  // 先长后短再长，逆元表要能共用
  for (int n : {1000, 3, 17, 16, 2, 65536, 65537, 500000})
  {
    // exp(x) 的第 i 项是 1/i!，相邻两项的比是 i
    Poly f(n);
    f[1] = 1;
    Poly h = poly_exp(f);
    CHECK((int)h.size() == n && h[0] == 1);
    for (int i = 1; i < n; ++i) CHECK((int)h[i] * i % mod == h[i - 1]);
    // f 的第 i 项是 1/i 时，exp(f) = 1/(1 - x)，系数全是 1
    for (int i = 1; i < n; ++i) f[i] = i == 1 ? 1 : (mod - mod / i) * f[mod % i] % mod;
    CHECK(poly_exp(f) == Poly(n, 1));
  }
  // 大长度：和的 exp 等于 exp 之积
  for (int n : {100000, 1 << 17, (1 << 17) + 1})
  {
    mt19937_64 rng(n);
    Poly a(n), b(n), c(n);
    for (int i = 1; i < n; ++i)
      a[i] = rng() % mod, b[i] = rng() % mod, c[i] = ((int)a[i] + b[i]) % mod;
    Poly h = convolve(poly_exp(a), poly_exp(b));
    h.resize(n);
    CHECK(poly_exp(c) == h);
  }

  stress("poly_poly_exp",
         [](mt19937_64& rng)
         {
           int n = rnd(rng, 0, rnd(rng, 0, 1) ? 40 : 300), t = rnd(rng, 0, 3);
           Poly f(n);
           for (u32& x : f) x = t == 0 ? mod - 1 : rng() % mod;
           // 大部分系数是 0
           if (t == 1)
             for (u32& x : f)
               if (rng() % 8) x = 0;
           if (n) f[0] = 0;
           record_case(f);
           CHECK(poly_exp(f) == slow_poly_exp(f));
           if (n <= 40) CHECK(poly_exp(f) == define_poly_exp(f));
         });
}
