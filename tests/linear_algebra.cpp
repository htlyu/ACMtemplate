#include "tests/test.hpp"
#include "algo/misc/dynamic_bitset.hpp"
#include "algo/linear_algebra/solution.hpp"
#include "algo/linear_algebra/matrix.hpp"
#include "algo/linear_algebra/determinant.hpp"
#include "algo/linear_algebra/gauss.hpp"
#include "algo/linear_algebra/xor_gauss.hpp"

// 直接按首行展开小行列式，用所有子式独立计算实矩阵秩。
int minor_det(const vector<vector<int>>& a, u64 rows, u64 cols)
{
  if (!rows) return 1;
  int i = countr_zero(rows), sum = 0, sign = 1;
  for (u64 mask = cols; mask; mask &= mask - 1)
  {
    int j = countr_zero(mask);
    sum += sign * a[i][j] * minor_det(a, rows ^ (1ULL << i), cols ^ (1ULL << j));
    sign = -sign;
  }
  return sum;
}

int minor_rank(const vector<vector<int>>& a, int m, int n)
{
  int rank = 0;
  for (u64 r = 1; r < (1ULL << m); ++r)
  {
    if (popcount(r) <= rank) continue;
    for (u64 c = 1; c < (1ULL << n); ++c)
      if (popcount(c) == popcount(r) && minor_det(a, r << 1, c << 1))
      {
        rank = popcount(r);
        break;
      }
  }
  return rank;
}

void test()
{
  vector<vector<long double>> large_rhs{
      {}, {0, 4, 8, 840000028}, {0, 8, 4, 840000020}, {0, 9, 4, 910000021}};
  auto large_result = gauss(large_rhs, 2);
  CHECK(large_result.unique());
  CHECK(abs((*large_result.x)[1] - 70000001) < 0.01L);
  CHECK(abs((*large_result.x)[2] - 70000003) < 0.01L);
  large_rhs[3][3] += 1;
  CHECK(!gauss(large_rhs, 2).x);
  const int big_mod = 2000000000;
  Matrix m(1, 1, big_mod);
  m[1][1] = -big_mod - 1;
  CHECK(m.pow(2)[1][1] == 1);
  CHECK(m.pow(0)[1][1] == 1);
  CHECK(Matrix(2, 2, 1).pow(0)[1][1] == 0);
  CHECK(determinant({{}}, 7) == 1);
  CHECK(determinant({{}, {0, 0, -big_mod - 1}, {0, big_mod - 1, 1}}, big_mod) ==
        big_mod - 1);
  auto scaled = gauss({{}, {0, 1e-20L, 0, 2e-20L}, {0, 0, 1e20L, -5e20L}}, 2);
  CHECK(scaled.unique() && abs((*scaled.x)[1] - 2) < 1e-12L &&
        abs((*scaled.x)[2] + 5) < 1e-12L);
  CHECK(gauss({{}, {0, 1, 1, 1}, {0, 1, 1 + 1e-16L, 1}}, 2).rank == 1);
  CHECK(!gauss({{}, {0, 0, 0, 1}}, 2).x);
  CHECK(gauss({{}}, 0).unique());
  CHECK(!gauss({{}}, 1).unique());

  stress("matrix",
         [](mt19937_64& rng)
         {
           int n = rnd(rng, 1, 5), m = rnd(rng, 1, 5), k = rnd(rng, 1, 5),
               p = rnd(rng, 1, 100);
           Matrix a(n, m, p), b(m, k, p);
           for (int i = 1; i <= n; ++i)
             for (int j = 1; j <= m; ++j) a[i][j] = rnd(rng, -200, 200);
           for (int i = 1; i <= m; ++i)
             for (int j = 1; j <= k; ++j) b[i][j] = rnd(rng, -200, 200);
           auto c = a * b;
           for (int i = 1; i <= n; ++i)
             for (int j = 1; j <= k; ++j)
             {
               int v = 0;
               for (int t = 1; t <= m; ++t) v += a[i][t] * b[t][j];
               CHECK(c[i][j] == (v % p + p) % p);
             }
           Matrix d(n, n, p), slow = d.pow(0);
           for (int i = 1; i <= n; ++i)
             for (int j = 1; j <= n; ++j) d[i][j] = rnd(rng, -100, 100);
           int exponent = rnd(rng, 0, 12);
           for (int i = 0; i < exponent; ++i) slow = slow * d;
           CHECK(slow.a == d.pow(exponent).a);
         });
  stress("determinant",
         [](mt19937_64& rng)
         {
           int n = rnd(rng, 0, 6), mod = rnd(rng, 1, 120);
           vector a(n + 1, vector<int>(n + 1));
           for (auto& row : a)
             for (int& x : row) x = rnd(rng, -9, 9);
           u64 mask = ((1ULL << n) - 1) << 1;
           int expected = minor_det(a, mask, mask);
           CHECK(determinant(a, mod) == (expected % mod + mod) % mod);
         });
  stress("gauss",
         [](mt19937_64& rng)
         {
           int m = rnd(rng, 0, 5), n = rnd(rng, 0, 4);
           vector a(m + 1, vector<int>(n + 2));
           vector b(m + 1, vector<long double>(n + 2));
           for (int i = 1; i <= m; ++i)
             for (int j = 1; j <= n + 1; ++j) b[i][j] = a[i][j] = rnd(rng, -2, 2);
           auto result = gauss(b, n);
           int rank = minor_rank(a, m, n);
           CHECK(result.rank == rank);
           CHECK(result.x.has_value() == (minor_rank(a, m, n + 1) == rank));
           CHECK(result.unique() == (result.x && rank == n));
           if (!result.x) return;
           for (int i = 1; i <= m; ++i)
           {
             long double rhs = 0;
             for (int j = 1; j <= n; ++j) rhs += a[i][j] * (*result.x)[j];
             CHECK(abs(rhs - a[i][n + 1]) < 1e-9L);
           }
         });
  // 满列秩之后多出的矛盾方程，以及首列没有主元的矛盾方程。
  vector<bitset<2>> a(3);
  a[1].set(1);
  a[2].set(1).set(0);
  auto contradiction = xor_gauss(a, 1);
  CHECK(contradiction.rank == 1 && !contradiction.x);
  a[1].reset();
  a[2].reset(1);
  CHECK(!xor_gauss(a, 1).x);
  vector<bitset<131>> large(132);
  for (int i = 1; i <= 130; ++i) large[i].set(i).set(0, i % 2 == 0);
  CHECK(xor_gauss(large, 130).unique());
  large[131].set(64);
  CHECK(!xor_gauss(large, 130).x);
  stress("xor_gauss",
         [](mt19937_64& rng)
         {
           int m = rnd(rng, 0, 12), n = rnd(rng, 0, 9);
           vector<DynamicBitset> a(m + 1, DynamicBitset(n + 1));
           vector<u64> mask(m + 1);
           vector<bool> rhs(m + 1);
           for (int i = 1; i <= m; ++i)
           {
             mask[i] = rng() % (1ULL << n);
             rhs[i] = rng() & 1;
             a[i].set(0, rhs[i]);
             for (int j = 1; j <= n; ++j) a[i].set(j, mask[i] >> (j - 1) & 1);
           }
           auto res = xor_gauss(a, n);
           int count = 0, homogeneous = 0;
           for (u64 s = 0; s < (1ULL << n); ++s)
           {
             bool ok = true, zero = true;
             for (int i = 1; i <= m; ++i)
             {
               bool parity = popcount(s & mask[i]) & 1;
               ok &= parity == rhs[i];
               zero &= !parity;
             }
             count += ok;
             homogeneous += zero;
           }
           CHECK(res.x.has_value() == (count > 0));
           CHECK(res.unique() == (count == 1));
           CHECK((1LL << (n - res.rank)) == homogeneous);
           if (!res.x) return;
           for (int i = 1; i <= m; ++i)
           {
             bool parity = false;
             for (int j = 1; j <= n; ++j) parity ^= a[i][j] && (*res.x)[j];
             CHECK(parity == rhs[i]);
           }
         });
}
