#include "tests/test.hpp"
#include "algo/poly/ntt.hpp"
#include "algo/poly/poly_inverse.hpp"
#include "algo/poly/multipoint_evaluation.hpp"
#include "algo/poly/fast_interpolation.hpp"

// 平方暴力：逐个加点，g 存答案，w 存已加各点的 (X - x[i]) 的乘积
Poly slow_interpolation(const Poly& x, const Poly& y)
{
  int n = x.size();
  Poly g(n), w(n + 1);
  w[0] = 1;
  auto at = [&](const Poly& f, int a)
  {
    int s = 0;
    for (int i = (int)f.size() - 1; i >= 0; --i) s = (s * a + f[i]) % mod;
    return s;
  };
  for (int i = 0; i < n; ++i)
  {
    int c = (y[i] + mod - at(g, x[i])) * qpow(at(w, x[i])) % mod;
    for (int j = 0; j < n; ++j) g[j] = (g[j] + c * w[j]) % mod;
    for (int j = n; j >= 0; --j) w[j] = ((mod - x[i]) * w[j] + (j ? w[j - 1] : 0)) % mod;
  }
  return g;
}

void test()
{
  CHECK(fast_interpolate({}, {}).empty());
  CHECK(fast_interpolate({5}, {7}) == Poly{7});
  CHECK(fast_interpolate({0, 1, 2}, {1, 2, 5}) == Poly{1, 0, 1});
  for (int n : {15, 16, 17, 31, 32, 33, 64, 65, 256, 257})
  {
    // 所有值相同，答案是常数
    Poly x(n), y(n, mod - 1), want(n);
    for (int i = 0; i < n; ++i) x[i] = mod - 1 - i;
    want[0] = mod - 1;
    CHECK(fast_interpolate(x, y) == want);
    // 只有一个点不是 0
    y.assign(n, 0), y[n / 2] = 1;
    CHECK(fast_interpolate(x, y) == slow_interpolation(x, y));
  }
  // 大规模，系数全不为 0：f 的第 i 项是 c · b^i，点值用等比求和直接算，插值应当还原 f
  for (int n : {100000, 1 << 17})
  {
    int b = 123456789, c = mod - 2;
    Poly x(n), y(n), f(n);
    for (int i = 0, v = c; i < n; ++i, v = v * b % mod)
    {
      f[i] = v;
      x[i] = i * 7001 % mod;
      int q = x[i] * b % mod;
      y[i] = q == 1 ? n * c % mod
                    : c * (qpow(q, n) + mod - 1) % mod * qpow(q + mod - 1) % mod;
    }
    CHECK(fast_interpolate(x, y) == f);
  }

  stress("poly_fast_interpolation",
         [](mt19937_64& rng)
         {
           int n = rnd(rng, 0, rnd(rng, 0, 3) ? 20 : 150), t = rnd(rng, 0, 2);
           set<int> s;
           while ((int)s.size() < n) s.insert(rng() % (t ? mod : n + 3));
           Poly x(s.begin(), s.end()), y(n);
           shuffle(x.begin(), x.end(), rng);
           for (u32& a : y) a = t == 2 ? rng() % 2 : rng() % mod;
           record_case(x, y);
           CHECK(fast_interpolate(x, y) == slow_interpolation(x, y));
         });
}
