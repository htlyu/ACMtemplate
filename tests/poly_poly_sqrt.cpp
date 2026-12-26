#include "tests/test.hpp"
#include "algo/poly/ntt.hpp"
#include "algo/poly/poly_inverse.hpp"
#include "algo/poly/poly_sqrt.hpp"

// 用 Cipolla 求 r² = c 的较小解，与模板里的方法无关。无解返回 -1
int slow_sqrt_mod(int c)
{
  if (qpow(c, mod / 2) != 1) return -1;
  int a = 0, w;
  do
  {
    ++a;
    w = (a * a + mod - c) % mod;
  } while (qpow(w, mod / 2) == 1);
  // 数 (x, y) 表示 x + y√w，求 (a + √w) 的 (mod+1)/2 次方
  auto mul = [&](pair<int, int> p, pair<int, int> q) -> pair<int, int>
  {
    return {(p.first * q.first + p.second * q.second % mod * w) % mod,
            (p.first * q.second + p.second * q.first) % mod};
  };
  pair<int, int> r{1, 0}, x{a, 1};
  for (int b = (mod + 1) / 2; b; b /= 2, x = mul(x, x))
    if (b % 2) r = mul(r, x);
  return min(r.first, mod - r.first);
}

// 平方暴力：逐项解出系数
Poly slow_poly_sqrt(const Poly& f)
{
  int n = f.size(), z = 0;
  while (z < n && !f[z]) ++z;
  if (z == n) return f;
  int r = z % 2 ? -1 : slow_sqrt_mod(f[z]);
  if (r < 0) return {};
  Poly g(n);
  int h = z / 2, c = qpow(2 * r);
  g[h] = r;
  for (int i = 1; i < n - z; ++i)
  {
    int s = 0;
    for (int j = 1; j < i; ++j) s = (s + (int)g[h + j] * g[h + i - j]) % mod;
    g[h + i] = (f[z + i] + mod - s) % mod * c % mod;
  }
  return g;
}

void test()
{
  CHECK(poly_sqrt({}).empty());
  CHECK(poly_sqrt({0}) == Poly{0} && poly_sqrt(Poly(20)) == Poly(20));
  CHECK(poly_sqrt({1}) == Poly{1} && poly_sqrt({9}) == Poly{3});
  CHECK(poly_sqrt({mod - 1}) == Poly{86583718});
  // 3 是原根，开不了根。最低非零项的次数是奇数也无解
  CHECK(poly_sqrt({3}).empty() && poly_sqrt({3, 1, 4}).empty());
  CHECK(poly_sqrt({0, 1}).empty() && poly_sqrt({0, 0, 0, 4, 1}).empty());
  CHECK(poly_sqrt({0, 0, 3, 1}).empty());
  CHECK(poly_sqrt({1, 2, 1}) == Poly{1, 1, 0});
  CHECK(poly_sqrt({0, 0, 4, 4, 1}) == Poly{0, 2, 1, 0, 0});
  CHECK(poly_sqrt({0, 0, 0, 0, 4}) == Poly{0, 0, 2, 0, 0});
  // 每个剩余的根都和 Cipolla 一致
  for (int c = 1; c <= 3000; ++c)
    for (int x : {c, mod - c})
    {
      Poly g = poly_sqrt({(u32)x});
      CHECK((g.empty() ? -1 : (int)g[0]) == slow_sqrt_mod(x));
    }
  // 3 的 2^k 次方：k = 0 无解，其余恰好走到求根循环的不同轮
  for (int k = 0, c = 3; k <= 24; ++k, c = c * c % mod)
  {
    Poly g = poly_sqrt({(u32)c});
    CHECK((g.empty() ? -1 : (int)g[0]) == slow_sqrt_mod(c) && g.empty() == !k);
  }
  // 每个小长度配每种低位零个数，段数从 1 到 16 都会出现
  for (int n = 1; n <= 70; ++n)
    for (int z = 0; z <= n; ++z)
    {
      mt19937_64 rng(n * 100 + z);
      Poly f(n);
      for (int i = z; i < n; ++i) f[i] = mod - 1 - rng() % 3;
      if (z < n) f[z] = 4;
      CHECK(poly_sqrt(f) == slow_poly_sqrt(f));
    }
  // 很长但只剩一两项不是 0
  {
    Poly f(100001), g(100001);
    f[100000] = 9, g[50000] = 3;
    CHECK(poly_sqrt(f) == g);
    f[99999] = 1;
    CHECK(poly_sqrt(f).empty());
    f[99999] = 0, f[99998] = 1, g[50000] = 0, g[49999] = 1;
    f[99999] = 6, f[100000] = 9, g[50000] = 3;
    CHECK(poly_sqrt(f) == g);
  }
  // 1/(1 - x) 的根，系数是 C(2i, i) 除以 4 的 i 次方
  for (int n : {1 << 17, (1 << 17) + 1, 100000, 500000})
  {
    Poly inv(2 * n + 1), want(n);
    inv[1] = want[0] = 1;
    for (int i = 2; i <= 2 * n; ++i) inv[i] = (mod - mod / i) * inv[mod % i] % mod;
    for (int i = 1; i < n; ++i)
      want[i] = (int)want[i - 1] * (2 * i - 1) % mod * inv[2 * i] % mod;
    CHECK(poly_sqrt(Poly(n, 1)) == want);
  }
  // 大长度：先平方再开根应当回到原来的多项式，前面带连续零
  for (int n : {1 << 17, 200000, 300001})
  {
    mt19937_64 rng(n);
    int z = 7;
    Poly g(n);
    for (int i = z; i < n - z; ++i) g[i] = rng() % mod;
    g[z] = 5;
    Poly f = convolve(g, g);
    f.resize(n);
    CHECK(poly_sqrt(f) == g);
  }

  stress("poly_poly_sqrt",
         [](mt19937_64& rng)
         {
           int n = rnd(rng, 0, rnd(rng, 0, 1) ? 10 : 300), t = rnd(rng, 0, 4);
           Poly f(n);
           for (u32& x : f) x = t == 0 ? mod - 1 : t == 1 ? 1 : rng() % mod;
           // 大部分系数是 0
           if (t == 2)
             for (u32& x : f)
               if (rng() % 8) x = 0;
           // 低位放一段连续零，再让最低的非零项大多有解
           int z = rnd(rng, 0, 2) ? 0 : rnd(rng, 0, n);
           fill(f.begin(), f.begin() + z, 0);
           if (z < n && rnd(rng, 0, 3))
           {
             int r = rnd(rng, 1, mod - 1);
             f[z] = r * r % mod;
           }
           record_case(f);
           CHECK(poly_sqrt(f) == slow_poly_sqrt(f));
         });
}
