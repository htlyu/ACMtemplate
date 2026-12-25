#include "tests/test.hpp"
#include "algo/tree/centroid_tree.hpp"

void test()
{
  // 只有一个点：任何非负的 k 都只得到自己，k 为负得 0。
  CentroidTree one(vector<vector<int>>(2), {0, 5});
  CHECK(one.query(1, 0) == 5 && one.query(1, inf) == 5 && one.query(1, -1) == 0);
  one.add(1, -7);
  CHECK(one.query(1, 3) == -2);

  // 链 1-2-3-4，点权 1、2、4、8。
  CentroidTree line({{}, {2}, {1, 3}, {2, 4}, {3}}, {0, 1, 2, 4, 8});
  CHECK(line.query(1, 0) == 1 && line.query(1, 2) == 7 && line.query(3, 1) == 14);
  line.add(4, -8);
  CHECK(line.query(3, 1) == 6 && line.query(2, 100) == 7);

  // 点 1 在链头、长度是 2 的幂加一时层数最多，正好用满每行的格子。
  for (int n : {2, 3, 4, 5, 8, 9, 16, 17, 32, 33, 64, 65, 128, 129, 256, 257})
  {
    vector<vector<int>> g(n + 1);
    vector<int> a(n + 1), sum(n + 1);
    for (int i = 1; i <= n; ++i)
    {
      if (i > 1) g[i].push_back(i - 1);
      if (i < n) g[i].push_back(i + 1);
      a[i] = i * i;
      sum[i] = sum[i - 1] + a[i];
    }
    CentroidTree t(g, a);
    for (int u = 1; u <= n; ++u)
      for (int k = 0; k <= n; ++k)
        CHECK(t.query(u, k) == sum[min(n, u + k)] - sum[max(0LL, u - k - 1)]);
  }

  // 十万个点的链和菊花，点权都是 10⁹，总和 10¹⁴。
  {
    int n = 100000, w = 1000000000;
    vector<vector<int>> line(n + 1), star(n + 1);
    for (int i = 2; i <= n; ++i)
    {
      line[i].push_back(i - 1);
      line[i - 1].push_back(i);
      star[i].push_back(1);
      star[1].push_back(i);
    }
    vector<int> a(n + 1, w);
    CentroidTree x(line, a), y(star, a);
    CHECK(x.query(1, n) == n * w && x.query(n, n - 2) == (n - 1) * w);
    CHECK(x.query(n / 2, 100) == 201 * w);
    CHECK(y.query(1, 1) == n * w && y.query(n, 1) == 2 * w && y.query(n, 2) == n * w);
  }

  stress("tree_centroid_tree",
         [](mt19937_64& rng)
         {
           int n = rnd(rng, 1, rnd(rng, 0, 9) ? 12 : 70), type = rnd(rng, 0, 4);
           vector<int> id(n + 1), a(n + 1);
           iota(id.begin(), id.end(), 0LL);
           shuffle(id.begin() + 1, id.end(), rng);
           vector<vector<int>> g(n + 1);
           // 两点距离用 Floyd 求，和点分树没有共用的步骤。
           vector d(n + 1, vector<int>(n + 1, n));
           for (int i = 1; i <= n; ++i)
           {
             d[i][i] = 0;
             a[i] = type == 4 ? 1 : rnd(rng, -1000000000, 1000000000);
           }
           for (int i = 2; i <= n; ++i)
           {
             // 依次是随机树、链、菊花、二叉树、毛毛虫。
             int p = rnd(rng, 1, i - 1);
             if (type == 1) p = i - 1;
             if (type == 2) p = 1;
             if (type == 3) p = i / 2;
             if (type == 4) p = max(1LL, i - rnd(rng, 1, 3));
             int u = id[i], v = id[p];
             g[u].push_back(v);
             g[v].push_back(u);
             d[u][v] = d[v][u] = 1;
           }
           for (int k = 1; k <= n; ++k)
             for (int i = 1; i <= n; ++i)
               for (int j = 1; j <= n; ++j) d[i][j] = min(d[i][j], d[i][k] + d[k][j]);
           record_case(n, g, a);
           CentroidTree t(g, a);
           for (int q = 0; q < 60; ++q)
           {
             int u = rnd(rng, 1, n);
             if (rnd(rng, 0, 1))
             {
               int x = rnd(rng, -1000000000, 1000000000);
               t.add(u, x);
               a[u] += x;
             }
             u = rnd(rng, 1, n);
             int k = rnd(rng, -1, n + 1), s = 0;
             for (int v = 1; v <= n; ++v)
               if (d[u][v] <= k) s += a[v];
             CHECK(t.query(u, k) == s);
           }
         });
}
