#include "tests/test.hpp"
#include "algo/poly/ntt.hpp"
#include "algo/poly/taylor_shift.hpp"

// 从高次到低次，每次乘 (x + c) 再加下一个系数
Poly slow_shift(const Poly& f, int c)
{
  int n = f.size();
  c = (c % mod + mod) % mod;
  Poly g(n);
  for (int i = n - 1; i >= 0; --i)
  {
    for (int j = n - 1; j >= 0; --j) g[j] = (c * g[j] + (j ? g[j - 1] : 0)) % mod;
    g[0] = (g[0] + f[i]) % mod;
  }
  return g;
}

void test()
{
  CHECK(taylor_shift({}, 3).empty());
  CHECK(taylor_shift({5}, 3) == Poly{5});
  CHECK(taylor_shift({0}, -3) == Poly{0});
  CHECK(taylor_shift({0, 1}, -1) == Poly{mod - 1, 1});
  CHECK(taylor_shift({1, 2, 3}, 1) == Poly{6, 8, 3});
  // c = 0 以及 c 是 mod 的倍数时不变
  CHECK(taylor_shift({1, 2, 3}, 0) == Poly{1, 2, 3});
  CHECK(taylor_shift({1, 2, 3}, -2 * mod) == Poly{1, 2, 3});
  // 末尾是 0，长度要保留
  CHECK(taylor_shift({1, 1, 0, 0}, 2) == Poly{3, 1, 0, 0});
  // 全 0 与全相同
  CHECK(taylor_shift(Poly(9), 7) == Poly(9));
  CHECK(taylor_shift(Poly(9, 1), 1) == slow_shift(Poly(9, 1), 1));
  // 长度在 2 的幂附近
  mt19937_64 rng(1);
  for (int n : {255, 256, 257, 700})
  {
    Poly f(n);
    for (u32& v : f) v = rng() % mod;
    int c = 1000000000000000000 - n;
    Poly g = taylor_shift(f, c);
    CHECK(g == slow_shift(f, c));
    CHECK(taylor_shift(g, -c) == f);
  }
  // 大规模：系数全是 mod-1，抽几个点比较 g(t) 和 f(t + c)
  {
    Poly f(200000, mod - 1);
    int c = -1000000000000000000;
    Poly g = taylor_shift(f, c);
    auto value = [](const Poly& p, int t)
    {
      int s = 0;
      t = (t % mod + mod) % mod;
      for (int i = ssize(p) - 1; i >= 0; --i) s = (s * t + p[i]) % mod;
      return s;
    };
    CHECK(g.size() == f.size());
    for (int t : {0, 1, 2, 12345, 998244352}) CHECK(value(g, t) == value(f, t + c));
  }
  stress("poly_taylor_shift",
         [](mt19937_64& rng)
         {
           int n = rnd(rng, 0, 40), small = rnd(rng, 0, 1);
           Poly f(n);
           for (u32& v : f) v = rnd(rng, 0, small ? 2 : mod - 1);
           int c = small ? rnd(rng, -3, 3) : rnd(rng, -inf / 4, inf / 4);
           record_case(f, c);
           Poly g = taylor_shift(f, c);
           CHECK(g == slow_shift(f, c));
           CHECK(taylor_shift(g, -c) == f);
         });
}
