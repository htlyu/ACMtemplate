#include "tests/test.hpp"
#include "algo/tree/tree_difference.hpp"
#include "algo/tree/hld.hpp"

using PathGraph = vector<vector<int>>;
using PathList = vector<array<int, 3>>;

// 暴力：从 v 出发找到 u 的唯一路径，沿途逐点逐边累加。
void check_paths(const PathGraph& g, int root, const PathList& paths)
{
  int n = ssize(g) - 1;
  vector<int> parent(n + 1), point(n + 1);
  map<pair<int, int>, int> edge;
  for (auto [a, b, w] : paths)
  {
    int u = a, v = b;
    auto dfs = [&](auto self, int x, int p) -> bool
    {
      bool on = x == u;
      for (int y : g[x])
        if (y != p && self(self, y, x))
        {
          edge[minmax(x, y)] += w;
          on = true;
        }
      if (on) point[x] += w;
      return on;
    };
    CHECK(dfs(dfs, v, 0));
  }
  LcaRmq t(g, root);
  auto res = tree_path_count(g, t, paths);
  // 借用树剖的 DFS 序建 LCA，答案不变。
  CHECK(tree_path_count(g, LcaRmq(Hld(g, root)), paths) == res);
  CHECK(ssize(res[0]) == n + 1 && ssize(res[1]) == n + 1);
  CHECK(res[1][root] == 0);
  for (int u = 1; u <= n; ++u)
  {
    CHECK(res[0][u] == point[u]);
    for (int v : g[u])
    {
      int son = t.in[u] > t.in[v] ? u : v;
      CHECK(res[1][son] == edge[minmax(u, v)]);
    }
  }
}

void test()
{
  check_paths({{}, {}}, 1, {});
  check_paths({{}, {}}, 1, {{1, 1, 7}, {1, 1, -2}});
  check_paths({{}, {2}, {1}}, 2, {{1, 2, 3}, {2, 2, 1}});
  check_paths({{}, {2, 3}, {1}, {1}}, 1, {{2, 3, 1}, {2, 1, 5}});

  // 邻接表只存儿子也可以。
  PathGraph down{{}, {2, 3}, {4}, {}, {}};
  auto [point, edge] = tree_path_count(down, LcaRmq(down), {{4, 3, 2}, {4, 2, 1}});
  CHECK(point == vector<int>{0, 2, 3, 2, 3} && edge == vector<int>{0, 0, 2, 2, 3});

  // 很深的链不能爆栈，每条路径都是整条链。
  int n = 200000;
  PathGraph g(n + 1);
  for (int i = 2; i <= n; ++i)
  {
    g[i - 1].push_back(i);
    g[i].push_back(i - 1);
  }
  auto deep = tree_path_count(g, LcaRmq(g, n / 2), PathList(1000, {1, n, 1000000000}));
  for (int u = 1; u <= n; ++u)
  {
    CHECK(deep[0][u] == 1000000000000);
    CHECK(deep[1][u] == (u == n / 2 ? 0 : 1000000000000));
  }

  stress("tree_tree_difference",
         [](mt19937_64& rng)
         {
           int n = rnd(rng, 1, 40), kind = rnd(rng, 0, 4);
           vector<int> id(n + 1);
           iota(id.begin(), id.end(), 0);
           shuffle(id.begin() + 1, id.end(), rng);
           PathGraph g(n + 1);
           for (int i = 2; i <= n; ++i)
           {
             int p = rnd(rng, 1, i - 1);
             if (kind == 1) p = i - 1;
             if (kind == 2) p = 1;
             if (kind == 3) p = max(1LL, i - rnd(rng, 1, 3));
             g[id[p]].push_back(id[i]);
             g[id[i]].push_back(id[p]);
           }
           for (auto& a : g) shuffle(a.begin(), a.end(), rng);
           int root = rnd(rng, 1, n), m = rnd(rng, 0, 30), big = rnd(rng, 0, 2);
           PathList paths(m);
           for (auto& [u, v, w] : paths)
           {
             u = rnd(rng, 1, n);
             v = rnd(rng, 0, 4) ? rnd(rng, 1, n) : u;
             w = big == 0 ? 1 : big == 1 ? rnd(rng, -5, 5) : rnd(rng, -1e9, 1e9);
           }
           record_case(n, root, g, paths);
           check_paths(g, root, paths);
         });
}
