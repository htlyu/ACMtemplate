#include "tests/test.hpp"
#include "algo/data_structure/persistent_dsu.hpp"

void test()
{
  PersistentDsu one(1);
  CHECK(one.size(0, 1) == 1 && one.same(0, 1, 1) && one.unite(0, 1, 1) == 0);

  // 点号跨过 8 的幂时层数会变。
  for (int n : {2, 7, 8, 9, 63, 64, 65, 511, 512, 513, 4096})
  {
    PersistentDsu d(n);
    vector<int> ver{0};
    for (int i = 2; i <= n; ++i) ver.push_back(d.unite(ver.back(), i - 1, i));
    for (int i = 1; i <= n; ++i)
    {
      CHECK(d.size(ver[i - 1], 1) == i);
      CHECK(d.same(ver[i - 1], 1, n) == (i == n));
    }
    CHECK(d.size(0, n) == 1);
    CHECK(d.unite(ver.back(), 1, n) == ver.back());
  }

  // 每次合并两个一样大的组，树最深。从一个中间版本再分出另一支。
  const int n = 1024;
  PersistentDsu d(n);
  int v = 0, half = 0;
  for (int w = 1; w < n; w *= 2)
  {
    half = v;
    for (int i = 1; i <= n; i += 2 * w) v = d.unite(v, i, i + 2 * w - 1);
  }
  int other = d.unite(half, 1, n);
  CHECK(d.same(half, 1, n) == false && d.size(half, 1) == n / 2);
  CHECK(d.size(v, 1) == n && d.size(other, n / 2) == n);
  for (int i = 1; i <= n; ++i)
  {
    int dep = 0;
    for (int x = i, p; (p = d.get(v, x)) > 0; x = p) ++dep;
    CHECK(dep <= 10 && d.find(half, i) == d.find(half, i <= n / 2 ? 1 : n));
  }

  stress("data_structure_persistent_dsu",
         [](mt19937_64& rng)
         {
           int n = rnd(rng, 1, rnd(rng, 0, 1) ? 10 : 80), m = 60;
           PersistentDsu d(n);
           // 暴力：每个版本存一份每个点的组号。
           vector<int> ver{0};
           vector<vector<int>> col(1, vector<int>(n + 1));
           iota(col[0].begin(), col[0].end(), 0LL);
           for (int q = 1; q <= m; ++q)
           {
             int k = rnd(rng, 0, 2) ? q - 1 : rnd(rng, 0, q - 1);
             int x = rnd(rng, 1, n), y = rnd(rng, 1, n);
             record_case(n, k, x, y);
             auto c = col[k];
             bool joined = c[x] == c[y];
             int from = c[y], to = c[x];
             replace(c.begin() + 1, c.end(), from, to);
             ver.push_back(d.unite(ver[k], x, y));
             CHECK((ver[q] == ver[k]) == joined);
             col.push_back(c);
             // 随机查一个版本，旧版本不能被改坏。
             int v = rnd(rng, 0, q), a = rnd(rng, 1, n), b = rnd(rng, 1, n);
             CHECK(d.same(ver[v], a, b) == (col[v][a] == col[v][b]));
             CHECK(d.size(ver[v], a) == ranges::count(col[v], col[v][a]));
           }
           for (int v = 0; v <= m; ++v)
           {
             for (int i = 1; i <= n; ++i)
             {
               int r = d.find(ver[v], i);
               CHECK(col[v][r] == col[v][i] && d.find(ver[v], r) == r);
               CHECK(d.size(ver[v], i) == ranges::count(col[v], col[v][i]));
             }
           }
         });
}
