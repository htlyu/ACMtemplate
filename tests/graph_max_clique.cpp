#include "tests/test.hpp"
#include "algo/graph/max_clique.hpp"
using CliqueInput = vector<array<int, 2>>;

// 选出的点不重复，两两都有边（独立集则两两都没有边），个数等于答案。
static void check_clique(int n, const CliqueInput& e, bool independent, int expected)
{
  auto a = max_clique(n, e, independent);
  CHECK(ssize(a) == expected);
  vector g(n + 1, vector<char>(n + 1));
  for (auto [u, v] : e) g[u][v] = g[v][u] = 1;
  for (int i = 0; i < ssize(a); ++i)
  {
    CHECK(1 <= a[i] && a[i] <= n);
    for (int j = 0; j < i; ++j) CHECK(a[i] != a[j] && g[a[i]][a[j]] != independent);
  }
}

// 枚举点集。
static int clique_by_subsets(int n, const CliqueInput& e, bool independent)
{
  int full = (1LL << n) - 1, best = 0;
  vector<int> adj(n, independent ? full : 0);
  for (auto [u, v] : e)
  {
    --u, --v;
    adj[u] = independent ? adj[u] & ~(1LL << v) : adj[u] | 1LL << v;
    adj[v] = independent ? adj[v] & ~(1LL << u) : adj[v] | 1LL << u;
  }
  for (int s = 0; s <= full; ++s)
  {
    bool ok = true;
    for (int u = 0; u < n; ++u)
      if (s >> u & 1) ok &= !(s & ~adj[u] & ~(1LL << u));
    if (ok) best = max(best, (int)popcount((u64)s));
  }
  return best;
}

// 不剪枝地按编号从小到大扩展，只用在边少的图上。
static int clique_by_search(int n, const CliqueInput& e)
{
  vector g(n + 1, vector<char>(n + 1));
  for (auto [u, v] : e) g[u][v] = g[v][u] = 1;
  auto go = [&](auto&& self, const vector<int>& p) -> int
  {
    int best = 0;
    for (int i = 0; i < ssize(p); ++i)
    {
      vector<int> q;
      for (int j = i + 1; j < ssize(p); ++j)
        if (g[p[i]][p[j]]) q.push_back(p[j]);
      best = max(best, 1 + self(self, q));
    }
    return best;
  };
  vector<int> p(n);
  iota(p.begin(), p.end(), 1LL);
  return go(go, p);
}

// 每次挑度数最大的点，分成选和不选两种，求最大独立集。边少时很快。
static int independent_by_branch(const vector<vector<int>>& g, vector<char> dead)
{
  int n = ssize(g) - 1, u = 0, most = -1, left = 0;
  for (int v = 1; v <= n; ++v)
  {
    if (dead[v]) continue;
    ++left;
    int d = 0;
    for (int x : g[v]) d += !dead[x];
    if (d > most) most = d, u = v;
  }
  // 剩下的点之间没有边，全选。
  if (most <= 0) return left;
  dead[u] = 1;
  int skip = independent_by_branch(g, dead);
  for (int x : g[u]) dead[x] = 1;
  return max(skip, 1 + independent_by_branch(g, dead));
}

void test()
{
  for (bool independent : {false, true})
  {
    check_clique(0, {}, independent, 0);
    check_clique(1, {}, independent, 1);
    check_clique(1, {{1, 1}}, independent, 1);
    check_clique(2, {{1, 2}, {2, 1}, {2, 2}}, independent, independent ? 1 : 2);
  }
  check_clique(5, {{1, 2}, {2, 3}, {3, 1}, {3, 4}, {4, 5}}, false, 3);
  check_clique(5, {{1, 2}, {2, 3}, {3, 1}, {3, 4}, {4, 5}}, true, 2);
  // 点数在 64 的倍数附近：没有边、边全有。
  for (int n : {63, 64, 65, 128, 129, 300})
  {
    CliqueInput full;
    for (int u = 1; u <= n; ++u)
      for (int v = 1; v < u; ++v) full.push_back({u, v});
    check_clique(n, {}, false, 1);
    check_clique(n, {}, true, n);
    check_clique(n, full, false, n);
    check_clique(n, full, true, 1);
  }
  // 60 个三角形，每个里选一个点。极大独立集有 3 的 60 次方个。
  CliqueInput triangles;
  for (int u = 1; u <= 180; u += 3)
    triangles.insert(triangles.end(), {{u, u + 1}, {u + 1, u + 2}, {u + 2, u}});
  check_clique(180, triangles, true, 60);
  // 12 个五元环，每个环最多选两个点。染色要三种颜色，剪枝最吃亏。
  CliqueInput rings;
  for (int i = 0; i < 60; ++i) rings.push_back({i + 1, i / 5 * 5 + (i + 1) % 5 + 1});
  check_clique(60, rings, true, 24);
  // 14 × 14 的方格，黑白间隔选一半。
  CliqueInput grid;
  for (int i = 0; i < 196; ++i)
  {
    if (i % 14 < 13) grid.push_back({i + 1, i + 2});
    if (i < 182) grid.push_back({i + 1, i + 15});
  }
  check_clique(196, grid, true, 98);

  stress("graph_max_clique_small",
         [](mt19937_64& rng)
         {
           int n = rnd(rng, 1, 11), m = rnd(rng, 0, rnd(rng, 0, 1) ? 80 : 20);
           CliqueInput e;
           for (int i = 0; i < m; ++i) e.push_back({rnd(rng, 1, n), rnd(rng, 1, n)});
           record_case(n, e);
           for (bool independent : {false, true})
             check_clique(n, e, independent, clique_by_subsets(n, e, independent));
         });
  stress("graph_max_clique_medium",
         [](mt19937_64& rng)
         {
           // 边少的图里再藏一个团，点数跨过 64 和 128。
           int n = rnd(rng, 50, 135), m = rnd(rng, 0, 5 * n);
           CliqueInput e;
           for (int i = 0; i < m; ++i) e.push_back({rnd(rng, 1, n), rnd(rng, 1, n)});
           vector<int> a(rnd(rng, 0, 8));
           for (int& u : a) u = rnd(rng, 1, n);
           for (int u : a)
             for (int v : a) e.push_back({u, v});
           record_case(n, e);
           check_clique(n, e, false, clique_by_search(n, e));
         });
  stress("graph_max_clique_dense",
         [](mt19937_64& rng)
         {
           // 边少的图求独立集，补图（几乎全有边）求团，两个答案相同。
           int n = rnd(rng, 12, 70), m = rnd(rng, 0, n < 40 ? n : n / 2);
           CliqueInput e, other;
           vector has(n + 1, vector<char>(n + 1));
           for (int i = 0; i < m; ++i)
           {
             int u = rnd(rng, 1, n), v = rnd(rng, 1, n);
             e.push_back({u, v});
             if (u != v) has[u][v] = has[v][u] = 1;
           }
           vector<vector<int>> g(n + 1);
           for (int u = 1; u <= n; ++u)
             for (int v = 1; v <= n; ++v)
             {
               if (has[u][v]) g[u].push_back(v);
               if (v < u && !has[u][v]) other.push_back({u, v});
             }
           record_case(n, e);
           int best = independent_by_branch(g, vector<char>(n + 1));
           check_clique(n, e, true, best);
           check_clique(n, other, false, best);
         });
}
