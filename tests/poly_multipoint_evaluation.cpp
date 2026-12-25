#include "tests/test.hpp"
#include "algo/poly/ntt.hpp"
#include "algo/poly/poly_inverse.hpp"
#include "algo/poly/multipoint_evaluation.hpp"

// 平方暴力：每个点单独从高位到低位代入
Poly slow_multipoint(const Poly& x, const Poly& f)
{
  Poly v;
  for (int a : x)
  {
    int s = 0;
    for (int i = (int)f.size() - 1; i >= 0; --i) s = (s * a + f[i]) % mod;
    v.push_back(s);
  }
  return v;
}

void test()
{
  CHECK(PointTree({}).eval({}).empty() && PointTree({}).eval({1, 2}).empty());
  CHECK(PointTree({5}).eval({}) == Poly{0});
  CHECK(PointTree({5}).eval({7}) == Poly{7});
  CHECK(PointTree({0, mod - 1, 2, 2}).eval({1, 2, 3}) == Poly{1, 2, 17, 17});
  // 点数和次数在 2 的幂附近，全是最大值，中途的和最大
  for (int n : {15, 16, 17, 31, 32, 33, 64, 65, 1023, 1024, 1025})
    for (int m : {1, 16, 17, 1024, 1025})
    {
      Poly x(n, mod - 1), f(m, mod - 1);
      CHECK(PointTree(x).eval(f) == slow_multipoint(x, f));
      for (int i = 0; i < n; ++i) x[i] = mod - 1 - i;
      CHECK(PointTree(x).eval(f) == slow_multipoint(x, f));
    }
  // 大规模，系数全不为 0：f 的第 i 项是 c · b^i，等比求和可以直接算出每个点的值
  // 点数和长度相差很大的情况也要对
  auto large = [](int n, int m)
  {
    mt19937_64 rng(n + m);
    int b = 123456789, c = mod - 2;
    Poly x(n), f(m), want(n);
    for (int i = 0, v = c; i < m; ++i, v = v * b % mod) f[i] = v;
    for (int i = 0; i < n; ++i)
    {
      x[i] = i ? rng() % mod : 0;
      int q = x[i] * b % mod;
      // 公比是 1 的概率极小，真遇到了就是 m 个 c 相加
      want[i] = q == 1 ? m % mod * c % mod
                       : c * (qpow(q, m) + mod - 1) % mod * qpow(q + mod - 1) % mod;
    }
    CHECK(PointTree(x).eval(f) == want);
  };
  large(100000, 100000), large(1 << 17, 1 << 17);
  large(1, 100000), large(17, 131073), large(100000, 1), large(65537, 40);

  stress("poly_multipoint_evaluation",
         [](mt19937_64& rng)
         {
           int big = rnd(rng, 0, 3) ? 20 : 300, t = rnd(rng, 0, 3);
           int n = rnd(rng, 0, big);
           Poly x(n);
           for (u32& a : x) a = t == 0 ? 0 : t == 1 ? rng() % 5 : rng() % mod;
           PointTree tree(x);
           // 同一棵树连着求两个长度不同的多项式
           for (int k = 0; k < 2; ++k)
           {
             Poly f(rnd(rng, 0, rnd(rng, 0, 3) ? 20 : 300));
             for (u32& a : f) a = t == 3 && rng() % 2 ? 0 : rng() % mod;
             record_case(x, f);
             CHECK(tree.eval(f) == slow_multipoint(x, f));
           }
         });
}
