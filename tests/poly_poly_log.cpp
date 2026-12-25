#include "tests/test.hpp"
#include "algo/poly/ntt.hpp"
#include "algo/poly/poly_inverse.hpp"
#include "algo/poly/poly_log.hpp"

// 平方暴力：由 i · f[i] = Σ j · q[j] · f[i-j] 逐项解出 q
Poly slow_poly_log(const Poly& f)
{
  int n = f.size();
  Poly q(n);
  for (int i = 1; i < n; ++i)
  {
    int s = f[i] * i % mod;
    for (int j = 1; j < i; ++j) s = (s + (mod - (int)q[j] * f[i - j] % mod) * j) % mod;
    q[i] = s * qpow(i) % mod;
  }
  return q;
}

// 按定义算，不用求导公式：ln(1 + u) = u - u²/2 + u³/3 - ...
Poly define_poly_log(Poly u)
{
  int n = u.size();
  Poly q(n), p(n);
  if (n) p[0] = 1, u[0] = 0;
  for (int k = 1; k < n; ++k)
  {
    // p 变成 u 的 k 次方
    Poly t(n);
    for (int i = 0; i < n; ++i)
      for (int j = 0; i + j < n; ++j) t[i + j] = (t[i + j] + (int)p[i] * u[j]) % mod;
    p = t;
    int c = k % 2 ? qpow(k) : mod - qpow(k);
    for (int i = 0; i < n; ++i) q[i] = (q[i] + c * p[i]) % mod;
  }
  return q;
}

void test()
{
  CHECK(poly_log({}).empty());
  CHECK(poly_log({1}) == Poly{0});
  CHECK(poly_log({1, 5}) == Poly{0, 5});
  CHECK(poly_log({1, 0, 0, 0, 0}) == Poly(5));
  // 常数项是 3 时，算出的是 f 除以 3 再取 ln
  CHECK(poly_log({3, 6, 9}) == poly_log({1, 2, 3}));
  // 每种长度都试一遍，块长在 2 的幂处变化。f = (1 + x)² 的 ln 是 ln(1 + x) 的两倍
  for (int n = 3; n <= 1100; ++n)
  {
    Poly f(n);
    f[0] = f[2] = 1, f[1] = 2, f = poly_log(f);
    for (int i = 1; i < n; ++i) CHECK((int)f[i] * i % mod == (i % 2 ? 2 : mod - 2));
  }
  // 先长后短再长，逆元表要能共用
  for (int n : {1000, 3, 17, 16, 2, 65536, 65537, 500000})
  {
    // 全相同：1 + x + x² + ... 的 ln 第 i 项是 1/i
    Poly q = poly_log(Poly(n, 1));
    CHECK((int)q.size() == n && q[0] == 0);
    for (int i = 1; i < n; ++i) CHECK((int)q[i] * i % mod == 1);
    // ln(1 + x) 的第 i 项是 1/i，奇数项为正，偶数项为负
    Poly f(n);
    f[0] = f[1] = 1, q = poly_log(f);
    for (int i = 1; i < n; ++i) CHECK((int)q[i] * i % mod == (i % 2 ? 1 : mod - 1));
  }
  // 大长度：乘积的 ln 等于 ln 之和
  for (int n : {100000, 1 << 17, (1 << 17) + 1})
  {
    mt19937_64 rng(n);
    Poly a(n), b(n);
    for (u32& x : a) x = rng() % mod;
    for (u32& x : b) x = rng() % mod;
    a[0] = b[0] = 1;
    Poly c = convolve(a, b);
    c.resize(n), a = poly_log(a), b = poly_log(b);
    for (int i = 0; i < n; ++i) a[i] = ((int)a[i] + b[i]) % mod;
    CHECK(poly_log(c) == a);
  }

  stress("poly_poly_log",
         [](mt19937_64& rng)
         {
           int n = rnd(rng, 0, rnd(rng, 0, 1) ? 40 : 300), t = rnd(rng, 0, 3);
           Poly f(n);
           for (u32& x : f) x = t == 0 ? mod - 1 : rng() % mod;
           // 大部分系数是 0
           if (t == 1)
             for (u32& x : f)
               if (rng() % 8) x = 0;
           if (n) f[0] = 1;
           record_case(f);
           CHECK(poly_log(f) == slow_poly_log(f));
           if (n <= 40) CHECK(poly_log(f) == define_poly_log(f));
         });
}
