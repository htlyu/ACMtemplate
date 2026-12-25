#include "tests/test.hpp"
#include "algo/math/exgcd.hpp"
#include "algo/linear_algebra/solution.hpp"
#include "algo/linear_algebra/gauss_mod.hpp"

using Table = vector<vector<int>>;

// 第 i 个方程左边的值，减去 k 倍常数，取模后调成非负。
int left_side(const vector<int>& a, const vector<int>& x, int n, int k, int mod)
{
  int s = -(a[n + 1] % mod) * k % mod;
  for (int j = 1; j <= n; ++j) s = (s + a[j] % mod * x[j]) % mod;
  return (s + mod) % mod;
}

// 不依赖暴力就能核对的性质：代回原方程、取值范围、能随便取的取 0。
void check_shape(const Table& a, int n, int mod, const GaussModSolution& s)
{
  if (!s.x)
  {
    CHECK(s.basis.empty() && !s.unique());
    return;
  }
  CHECK(ssize(*s.x) == n + 1 && ssize(s.basis) == n - s.rank);
  CHECK(s.unique() == s.basis.empty());
  auto inside = [&](const vector<int>& v)
  { return ranges::all_of(v, [&](int y) { return 0 <= y && y < mod; }); };
  CHECK(inside(*s.x));
  for (int i = 1; i < ssize(a); ++i) CHECK(!left_side(a[i], *s.x, n, 1, mod));
  // 每个基向量最后一个非 0 位是 1，别的基向量和 x 在这一位都是 0。
  vector<int> last;
  for (auto& v : s.basis)
  {
    CHECK(ssize(v) == n + 1 && inside(v));
    for (int i = 1; i < ssize(a); ++i) CHECK(!left_side(a[i], v, n, 0, mod));
    int j = n;
    while (j && !v[j]) --j;
    CHECK(j && v[j] == 1 && !(*s.x)[j]);
    last.push_back(j);
  }
  for (int i = 0; i < ssize(last); ++i)
    for (int k = 0; k < ssize(last); ++k) CHECK(s.basis[k][last[i]] == (i == k));
}

void test()
{
  const vector<int> primes{2, 3, 998244353, 1000000007, 1999999973};
  for (int p : primes)
  {
    // 没有方程、没有未知量。
    auto s = gauss_mod({{}}, 0, p);
    CHECK(s.unique() && s.rank == 0 && s.basis.empty());
    CHECK(!gauss_mod({{}, {0, 1}}, 0, p).x);
    CHECK(gauss_mod({{}, {0, p}}, 0, p).unique());
    s = gauss_mod({{}}, 2, p);
    CHECK(s.rank == 0 && *s.x == vector<int>(3));
    CHECK(s.basis == Table{{0, 1, 0}, {0, 0, 1}});
    // 0 = 1 无解，后面的方程仍要计入秩。
    s = gauss_mod({{}, {0, 0, 0, 1}, {0, 1, 0, 0}}, 2, p);
    CHECK(!s.x && s.rank == 1);
    // x + y = 1 写了两遍，再加一条矛盾的。
    s = gauss_mod({{}, {0, 1, 1, 1}, {0, 1, 1, 1}}, 2, p);
    CHECK(*s.x == vector<int>{0, 1, 0} && s.basis == Table{{0, p - 1, 1}});
    CHECK(!gauss_mod({{}, {0, 1, 1, 1}, {0, 1, 1, 0}}, 2, p).x);
    // 全是 p-1，乘积最大。
    Table a(41, vector<int>(42, p - 1));
    s = gauss_mod(a, 40, p);
    CHECK(s.rank == 1);
    check_shape(a, 40, p, s);
    // 对角线是 0，其余是 p-1，每步都要减很大的乘积。
    for (int i = 1; i <= 40; ++i) a[i][i] = 0;
    check_shape(a, 40, p, gauss_mod(a, 40, p));
    // 方程多、未知量少，再反过来。a[i][j] = (i+j)² 展开后秩不超过 3。
    for (auto [m, n] : {pair{90, 60}, {60, 90}})
    {
      a.assign(m + 1, vector<int>(n + 2));
      for (int i = 1; i <= m; ++i)
        for (int j = 1; j <= n + 1; ++j) a[i][j] = (i + j) * (i + j) - p;
      s = gauss_mod(a, n, p);
      CHECK(s.x && s.rank == (p == 2 ? 2 : 3));
      check_shape(a, n, p, s);
      // 第 i 行从第 2i 列起头，奇数列都能随便取，基向量很多。
      mt19937_64 g(p);
      for (int i = 1; i <= m; ++i)
        for (int j = 1; j <= n + 1; ++j)
          a[i][j] = j == i * 2 ? 1 : j > i * 2 ? p - 1 - rnd(g, 0, 1) : 0;
      shuffle(a.begin() + 1, a.end(), g);
      s = gauss_mod(a, n, p);
      CHECK(s.rank == n / 2);
      check_shape(a, n, p, s);
    }
  }
  stress("linear_algebra_gauss_mod_brute",
         [](mt19937_64& rng)
         {
           const array<int, 4> small{2, 3, 5, 7};
           int p = small[rnd(rng, 0, 3)], n = rnd(rng, 0, p < 5 ? 5 : 3);
           int m = rnd(rng, 0, 5), zero = rnd(rng, 0, 3);
           int big = rnd(rng, 0, 1) ? 10 : 1000000000;
           Table a(m + 1, vector<int>(n + 2));
           for (int i = 1; i <= m; ++i)
             for (int j = 1; j <= n + 1; ++j)
               a[i][j] = rnd(rng, 0, 3) < zero ? 0 : rnd(rng, -big, big);
           record_case(a, n, p);
           auto s = gauss_mod(a, n, p);
           // 枚举所有 x。左边能得到的不同结果共有 p 的 rank 次方种。
           set<vector<int>> image, want;
           vector<int> x(n + 1);
           while (true)
           {
             vector<int> l;
             bool ok = true;
             for (int i = 1; i <= m; ++i)
             {
               l.push_back(left_side(a[i], x, n, 0, p));
               ok &= !left_side(a[i], x, n, 1, p);
             }
             image.insert(l);
             if (ok) want.insert(x);
             int j = n;
             while (j && x[j] == p - 1) x[j--] = 0;
             if (!j) break;
             ++x[j];
           }
           int cnt = 1;
           for (int i = 0; i < s.rank; ++i) cnt *= p;
           CHECK(cnt == ssize(image) && s.x.has_value() == !want.empty());
           check_shape(a, n, p, s);
           if (!s.x) return;
           // x 加上基的所有组合，正好是全部解。
           set<vector<int>> got{*s.x};
           for (auto& v : s.basis)
           {
             auto old = got;
             for (auto y : old)
               for (int k = 1; k < p; ++k)
               {
                 for (int j = 1; j <= n; ++j) y[j] = (y[j] + v[j]) % p;
                 got.insert(y);
               }
           }
           CHECK(got == want);
         });
  stress("linear_algebra_gauss_mod_large",
         [&](mt19937_64& rng)
         {
           // 先定好秩：前 r 行第 i 个系数起头，其余行是它们的组合，再打乱。
           int p = primes[rnd(rng, 0, ssize(primes) - 1)], n = rnd(rng, 1, 20);
           int m = rnd(rng, 1, 20), r = rnd(rng, 0, min(n, m));
           Table a(m + 1, vector<int>(n + 2));
           for (int i = 1; i <= r; ++i)
           {
             a[i][i] = 1;
             for (int j = i + 1; j <= n + 1; ++j) a[i][j] = rnd(rng, 0, p - 1);
           }
           for (int i = r + 1; i <= m; ++i)
             for (int k = 1; k <= r; ++k)
             {
               int t = rnd(rng, 0, p - 1);
               for (int j = k; j <= n + 1; ++j) a[i][j] = (a[i][j] + t * a[k][j]) % p;
             }
           bool bad = r < m && rnd(rng, 0, 1);
           if (bad) a[m][n + 1] += rnd(rng, 1, p - 1);
           vector<int> id(n + 1);
           iota(id.begin(), id.end(), 0);
           shuffle(id.begin() + 1, id.end(), rng);
           shuffle(a.begin() + 1, a.end(), rng);
           for (auto& v : a)
           {
             auto w = v;
             for (int j = 1; j <= n; ++j) v[j] = w[id[j]] - rnd(rng, 0, 1) * p;
           }
           record_case(a, n, p);
           auto s = gauss_mod(a, n, p);
           CHECK(s.rank == r && s.x.has_value() == !bad);
           check_shape(a, n, p, s);
         });
}
