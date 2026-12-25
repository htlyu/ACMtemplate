#include "tests/test.hpp"
#include "algo/poly/ntt.hpp"
#include "algo/poly/poly_inverse.hpp"
#include "algo/poly/poly_log.hpp"
#include "algo/poly/poly_exp.hpp"
#include "algo/poly/taylor_shift.hpp"
#include "algo/math/binomial.hpp"
#include "algo/poly/counting_series.hpp"

// 全部用平方递推算到 N，只用加法和乘法，不碰多项式
const int N = 300;
struct SlowSeries
{
  Poly part, bell, ber, con;
  vector<Poly> c, s1, s2;
  SlowSeries()
  {
    // 分拆数：完全背包，物品是 1 到 N
    part.assign(N + 1, 0), part[0] = 1;
    for (int v = 1; v <= N; ++v)
      for (int i = v; i <= N; ++i) part[i] = (part[i] + part[i - v]) % mod;
    // 组合数与两类斯特林数的加法递推，第 i 行长 N+2，方便往前看一项
    c = s1 = s2 = vector<Poly>(N + 2, Poly(N + 2));
    c[0][0] = s1[0][0] = s2[0][0] = 1;
    for (int i = 1; i <= N + 1; ++i)
      for (int j = 0; j <= i; ++j)
      {
        c[i][j] = ((j ? c[i - 1][j - 1] : 0) + c[i - 1][j]) % mod;
        s1[i][j] = ((j ? s1[i - 1][j - 1] : 0) + (i - 1) * s1[i - 1][j]) % mod;
        s2[i][j] = ((j ? s2[i - 1][j - 1] : 0) + j * s2[i - 1][j]) % mod;
      }
    bell.assign(N + 1, 0), ber = con = bell;
    bell[0] = ber[0] = 1;
    for (int i = 1; i <= N; ++i)
    {
      // 最后一个东西所在的组以外还有 j 个；B 满足 Σ C(i+1, j) B[j] = 0
      int s = 0, t = 0;
      for (int j = 0; j < i; ++j)
      {
        s = (s + (int)c[i - 1][j] * bell[j]) % mod;
        t = (t + (int)c[i + 1][j] * ber[j]) % mod;
      }
      bell[i] = s, ber[i] = (mod - t) * qpow(i + 1) % mod;
      // 所有图减去“1 号点所在连通块只有 j 个点”的图
      s = qpow(2, i * (i - 1) / 2);
      for (int j = 1; j < i; ++j)
      {
        int rest = qpow(2, (i - j) * (i - j - 1) / 2);
        s = (s + (mod - rest) * c[i - 1][j - 1] % mod * con[j]) % mod;
      }
      con[i] = s;
    }
  }
};

Poly head(const Poly& f, int n)
{
  return Poly(f.begin(), f.begin() + n + 1);
}

void test()
{
  static SlowSeries slow;
  auto same = [&](int n)
  {
    CHECK(partition_numbers(n) == head(slow.part, n));
    CHECK(bell_numbers(n) == head(slow.bell, n));
    CHECK(stirling_first_row(n) == head(slow.s1[n], n));
    CHECK(stirling_second_row(n) == head(slow.s2[n], n));
    CHECK(bernoulli_numbers(n) == head(slow.ber, n));
    CHECK(connected_graph_numbers(n) == head(slow.con, n));
  };
  // n = 0 与 n = 1
  CHECK(partition_numbers(0) == Poly{1});
  CHECK(bell_numbers(0) == Poly{1});
  CHECK(stirling_first_row(0) == Poly{1});
  CHECK(stirling_second_row(0) == Poly{1});
  CHECK(bernoulli_numbers(0) == Poly{1});
  CHECK(connected_graph_numbers(0) == Poly{0});
  CHECK(stirling_first_row(1) == Poly{0, 1});
  CHECK(stirling_second_row(1) == Poly{0, 1});
  CHECK(bernoulli_numbers(1) == Poly{1, (mod - 1) / 2});
  // 查得到的真实数值
  CHECK(partition_numbers(10) == Poly{1, 1, 2, 3, 5, 7, 11, 15, 22, 30, 42});
  CHECK(partition_numbers(100)[100] == 190569292);
  CHECK(bell_numbers(8) == Poly{1, 1, 2, 5, 15, 52, 203, 877, 4140});
  CHECK(stirling_first_row(5) == Poly{0, 24, 50, 35, 10, 1});
  CHECK(stirling_second_row(5) == Poly{0, 1, 15, 25, 10, 1});
  CHECK(connected_graph_numbers(7) == Poly{0, 1, 1, 4, 38, 728, 26704, 1866256});
  // 所有小长度都试一遍
  for (int n = 0; n <= N; ++n) same(n);

  // 大规模，长度在 2 的幂附近
  for (int n : {65535, 65536, 100003})
  {
    int fac = 1, a = 0, b = 0;
    for (int i = 1; i <= n; ++i) fac = fac * i % mod;
    // 一行第一类斯特林数之和是 n!，一行第二类之和是贝尔数
    Poly f = stirling_first_row(n), g = stirling_second_row(n);
    CHECK(ssize(f) == n + 1 && ssize(g) == n + 1);
    for (int x : f) a += x;
    for (int x : g) b += x;
    CHECK(a % mod == fac && b % mod == bell_numbers(n)[n]);
    // C(n, 2) 是两类斯特林数的倒数第二项
    CHECK(f[n - 1] == n * (n - 1) / 2 % mod && g[n - 1] == f[n - 1]);
    // 分成 3 个非空组：容斥得 (3ⁿ - 3·2ⁿ + 3) / 6
    CHECK(g[3] == (qpow(3, n) + (mod - 3) * qpow(2, n) + 3) % mod * qpow(6) % mod);
    // 用伯努利数求 0 到 m-1 的 n 次方和，与直接加对比
    Poly B = bernoulli_numbers(n);
    Binomial c(n + 1, mod);
    int m = 12, s = 0, t = 0;
    for (int i = 0; i < m; ++i) s = (s + qpow(i, n)) % mod;
    for (int j = 0, p = qpow(m, n + 1), v = qpow(m); j <= n; ++j, p = p * v % mod)
      t = (t + c.C(n + 1, j) * B[j] % mod * p) % mod;
    CHECK(s == t * qpow(n + 1) % mod);
    // 连通图拼起来是所有图
    Poly h = connected_graph_numbers(n);
    for (int i = 0; i <= n; ++i) h[i] = h[i] * c.g[i] % mod;
    h = poly_exp(h);
    CHECK(h[n] * c.f[n] % mod == qpow(2, n * (n - 1) / 2));
  }
  // 分拆数用五边形数递推核对：前一万项全查，更长的只查最后 50 项
  for (int n : {10000, 65535, 65536, 1000000})
  {
    Poly f = partition_numbers(n);
    CHECK(ssize(f) == n + 1 && f[0] == 1);
    for (int i = n > 10000 ? n - 50 : 1; i <= n; ++i)
    {
      int s = 0;
      for (int k = 1; k * (3 * k - 1) / 2 <= i; ++k)
      {
        int x = f[i - k * (3 * k - 1) / 2];
        if (k * (3 * k + 1) / 2 <= i) x += f[i - k * (3 * k + 1) / 2];
        s += k % 2 ? x : -x;
      }
      CHECK((s % mod + mod) % mod == f[i]);
    }
  }
  stress("poly_counting_series",
         [&](mt19937_64& rng)
         {
           int n = rnd(rng, 0, rnd(rng, 0, 1) ? 20 : N);
           record_case(n);
           same(n);
         });
}
