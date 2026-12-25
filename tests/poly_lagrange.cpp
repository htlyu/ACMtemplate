#include "tests/test.hpp"
#include "algo/poly/mod_poly.hpp"
#include "algo/poly/lagrange.hpp"

// 从高次到低次逐项代入
int value(const Poly& f, int k)
{
  k = (k % mod + mod) % mod;
  int s = 0;
  for (int i = ssize(f) - 1; i >= 0; --i) s = (s * k + f[i]) % mod;
  return s;
}

void test()
{
  // 没有点，一个点（常数）
  CHECK(lagrange_at({}, 5) == 0);
  CHECK(lagrange_at({7}, 0) == 7);
  CHECK(lagrange_at({7}, 1000000000000000000) == 7);
  CHECK(lagrange_interpolate({}, {}).empty());
  CHECK(lagrange_interpolate({0}, {7}) == Poly{7});
  CHECK(lagrange_interpolate({9}, {0}) == Poly{0});
  // f(x) = x
  CHECK(lagrange_at({0, 1}, -1) == mod - 1);
  CHECK(lagrange_at({0, 1}, mod) == 0);
  CHECK(lagrange_at({0, 1}, mod + 3) == 3);
  // 全相同，结果是常数，高次项为 0
  CHECK(lagrange_at({4, 4, 4, 4}, -100) == 4);
  CHECK(lagrange_interpolate({3, 0, 8, mod - 1}, {4, 4, 4, 4}) == Poly{4, 0, 0, 0});
  CHECK(lagrange_interpolate({1, 2, 4}, {1, 4, 16}) == Poly{0, 0, 1});
  // 自然数幂和，和逐个相加比较
  for (int k = 0; k <= 12; ++k)
  {
    Poly y{0};
    for (int i = 1; i <= k + 1; ++i) y.push_back((y.back() + qpow(i, k)) % mod);
    for (int n = 0, s = 0; n <= 60; ++n)
    {
      if (n) s = (s + qpow(n, k)) % mod;
      CHECK(lagrange_at(y, n) == s);
    }
  }
  // 大一些的规模
  {
    mt19937_64 rng(1);
    Poly f(500), x(500), y, z;
    for (u32& v : f) v = rng() % mod;
    for (int i = 0; i < 500; ++i) x[i] = (i * 1000003 + 7) % mod;
    for (int i = 0; i < 500; ++i) y.push_back(value(f, i)), z.push_back(value(f, x[i]));
    for (int k : Poly{0, 499, 500, mod - 1}) CHECK(lagrange_at(y, k) == value(f, k));
    CHECK(lagrange_interpolate(x, z) == f);
  }
  // 系数和坐标都取到最大的 mod-1，检查乘法不溢出
  {
    int n = 300;
    Poly x(n), y(n, mod - 1), z, f(n, mod - 1), want(n);
    for (int i = 0; i < n; ++i) x[i] = mod - 1 - i, z.push_back(value(f, x[i]));
    want[0] = mod - 1;
    CHECK(lagrange_interpolate(x, y) == want);
    CHECK(lagrange_interpolate(x, z) == f);
  }
  // 一百万个点，f(x) = x³ - 1。k 取点内、点外、负数和很大的数
  {
    int n = 1000000;
    Poly y(n), f{mod - 1, 0, 0, 1};
    for (int i = 0; i < n; ++i) y[i] = value(f, i);
    for (int k : {0LL, n - 1, n, -1LL, 1 - mod, -n - mod, inf / 4, -inf / 4})
      CHECK(lagrange_at(y, k) == value(f, k));
  }
  stress("poly_lagrange",
         [](mt19937_64& rng)
         {
           int n = rnd(rng, 1, 12), small = rnd(rng, 0, 1);
           Poly f(n), y, x, z;
           for (u32& v : f) v = rnd(rng, 0, small ? 2 : mod - 1);
           int k = small ? rnd(rng, -15, 15) : rnd(rng, -inf / 4, inf / 4);
           record_case(f, k);
           for (int i = 0; i < n; ++i) y.push_back(value(f, i));
           CHECK(lagrange_at(y, k) == value(f, k));
           for (int i = 0; i < n; ++i) CHECK(lagrange_at(y, i) == y[i]);
           // 次序打乱、两两不同的点，可能含 0 和 mod-1
           while (ssize(x) < n)
           {
             int v = small ? (rnd(rng, -8, 8) + mod) % mod : rnd(rng, 0, mod - 1);
             if (ranges::find(x, v) == x.end()) x.push_back(v), z.push_back(value(f, v));
           }
           record_case(x, z);
           CHECK(lagrange_interpolate(x, z) == f);
           // y 随便给，直接检查求出的多项式经过每个点
           for (u32& v : z) v = small ? 0 : rnd(rng, 0, mod - 1);
           if (small) z[rnd(rng, 0, n - 1)] = 1;
           record_case(x, z);
           Poly g = lagrange_interpolate(x, z);
           CHECK(ssize(g) == n);
           for (int i = 0; i < n; ++i) CHECK(value(g, x[i]) == z[i]);
         });
}
