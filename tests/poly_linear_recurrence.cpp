#include "tests/test.hpp"
#include "algo/poly/ntt.hpp"
#include "algo/poly/poly_inverse.hpp"
#include "algo/poly/linear_recurrence.hpp"

// 逐项递推到第 k 项
vector<int> slow_recurrence(const Poly& a, const Poly& c, int k)
{
  int d = c.size() - 1;
  vector<int> s(a.begin(), a.begin() + d);
  for (int i = d; i <= k; ++i)
  {
    int x = 0;
    for (int j = 1; j <= d; ++j) x = (x + (int)c[j] * s[i - j]) % mod;
    s.push_back(x);
  }
  return s;
}
// 矩阵快速幂，k 可以很大，d 要小
int matrix_recurrence(const Poly& a, const Poly& c, int k)
{
  int d = c.size() - 1;
  using Mat = vector<vector<int>>;
  auto mul = [&](const Mat& x, const Mat& y)
  {
    Mat z(d, vector<int>(d));
    for (int i = 0; i < d; ++i)
      for (int j = 0; j < d; ++j)
        for (int t = 0; t < d; ++t) z[i][j] = (z[i][j] + x[i][t] * y[t][j]) % mod;
    return z;
  };
  // 状态是连续 d 项，乘一次后移一项
  Mat m(d, vector<int>(d)), r = m;
  for (int i = 0; i < d; ++i) r[i][i] = 1, m[d - 1][i] = c[d - i];
  for (int i = 0; i + 1 < d; ++i) m[i][i + 1] = 1;
  for (; k; k /= 2, m = mul(m, m))
    if (k % 2) r = mul(r, m);
  int s = 0;
  for (int i = 0; i < d; ++i) s = (s + r[0][i] * a[i]) % mod;
  return s;
}
// 竖式除法求 P / Q 的前 k + 1 项
Poly slow_fraction(const Poly& P, const Poly& Q, int k)
{
  Poly s(k + 1);
  int g = qpow(Q[0]);
  for (int i = 0; i <= k; ++i)
  {
    int x = i < ssize(P) ? P[i] : 0;
    for (int j = 1; j <= i && j < ssize(Q); ++j)
      x = (x + (int)(mod - Q[j]) * s[i - j]) % mod;
    s[i] = x * g % mod;
  }
  return s;
}

void test()
{
  // 斐波那契
  CHECK(linear_recurrence({0, 1}, {0, 1, 1}, 0) == 0);
  CHECK(linear_recurrence({0, 1}, {0, 1, 1}, 1) == 1);
  CHECK(linear_recurrence({0, 1}, {0, 1, 1}, 10) == 55);
  // 只有一项的递推是等比数列
  CHECK(linear_recurrence({5}, {0, 3}, 1000000007) == 5 * qpow(3, 1000000007) % mod);
  CHECK(linear_recurrence({5}, {0, 1}, 1000000000000000000) == 5);
  // d = 0 是全 0 数列，系数全 0 时从第 d 项起是 0
  CHECK(linear_recurrence({}, {0}, 0) == 0);
  CHECK(linear_recurrence({}, {0}, 1000000000000000000) == 0);
  CHECK(linear_recurrence({7, 8}, {0, 0, 0}, 1) == 8);
  CHECK(linear_recurrence({7, 8}, {0, 0, 0}, 1000000000000000000) == 0);
  CHECK(fraction_coefficient({}, {3}, 5) == 0);
  CHECK(fraction_coefficient({6, 9}, {3}, 1) == 3);
  CHECK(fraction_coefficient({6, 9}, {3}, 2) == 0);
  // 用 1、2 元凑数
  CHECK(fraction_coefficient({1}, {1, mod - 1, mod - 1, 1}, 5) == 3);
  // 大长度：1 / (1 - x^d) 只有 d 的倍数处是 1
  for (int d : {1 << 15, (1 << 15) + 1, 50000})
  {
    Poly q(d + 1);
    q[0] = 1, q[d] = mod - 1;
    int k = 1000000000000000 / d * d;
    CHECK(fraction_coefficient({1}, q, k) == 1);
    CHECK(fraction_coefficient({1}, q, k + 1) == 0);
    CHECK(fraction_coefficient({0, 1}, q, k + 1) == 1);
  }

  auto random_poly = [](mt19937_64& rng, int n)
  {
    int t = rnd(rng, 0, 3);
    Poly f(n);
    for (u32& x : f) x = t == 0 ? mod - 1 : t == 1 ? rng() % 3 : rng() % mod;
    return f;
  };
  // 长的随机递推与逐项递推比，数值也试一遍全取最大
  {
    mt19937_64 rng(1);
    for (int d : {511, 512, 513, 1500, 2048})
      for (int big : {0, 1})
      {
        Poly a(d), c(d + 1);
        for (u32& x : a) x = big ? mod - 1 : rng() % mod;
        for (u32& x : c) x = big ? mod - 1 : rng() % mod;
        for (int k : {0LL, d - 1, d, 5000LL, 6001LL})
          CHECK(linear_recurrence(a, c, k) == slow_recurrence(a, c, max(k, d))[k]);
      }
  }

  stress("poly_linear_recurrence_small",
         [&](mt19937_64& rng)
         {
           int d = rnd(rng, 0, rnd(rng, 0, 1) ? 5 : 40), k = rnd(rng, 0, 300);
           // 多给几项不影响答案，c[0] 不用
           Poly a = random_poly(rng, d + rnd(rng, 0, 2)), c = random_poly(rng, d + 1);
           record_case(a, c, k);
           CHECK(linear_recurrence(a, c, k) == (d ? slow_recurrence(a, c, k)[k] : 0));
         });
  stress("poly_linear_recurrence_big",
         [&](mt19937_64& rng)
         {
           int d = rnd(rng, 1, 5), k = rnd(rng, 0, 1000000000000000000);
           Poly a = random_poly(rng, d), c = random_poly(rng, d + 1);
           record_case(a, c, k);
           CHECK(linear_recurrence(a, c, k) == matrix_recurrence(a, c, k));
         });
  // k 很大，分子比分母长：先用竖式除法越过分子，剩下的是递推，用矩阵算
  stress("poly_fraction_coefficient_big",
         [&](mt19937_64& rng)
         {
           int d = rnd(rng, 1, 4), n = rnd(rng, 0, 20);
           Poly P = random_poly(rng, n), Q = random_poly(rng, d + 1);
           if (!Q[0]) Q[0] = 2;
           int k = rnd(rng, n, 1000000000000000000);
           record_case(P, Q, k);
           Poly s = slow_fraction(P, Q, n + d), c(d + 1);
           for (int i = 1; i <= d; ++i) c[i] = (mod - Q[i]) * qpow(Q[0]) % mod;
           Poly head(s.begin() + n, s.begin() + n + d);
           CHECK(fraction_coefficient(P, Q, k) == matrix_recurrence(head, c, k - n));
         });
  stress("poly_fraction_coefficient",
         [&](mt19937_64& rng)
         {
           Poly P = random_poly(rng, rnd(rng, 0, 20)),
                Q = random_poly(rng, rnd(rng, 1, 20));
           if (!Q[0]) Q[0] = 1;
           record_case(P, Q);
           Poly s = slow_fraction(P, Q, 100);
           for (int t = 0; t < 10; ++t)
           {
             int k = rnd(rng, 0, 100);
             CHECK(fraction_coefficient(P, Q, k) == s[k]);
           }
         });
}
