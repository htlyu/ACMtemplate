#include "tests/test.hpp"
#include "algo/graph/global_min_cut.hpp"
using CutInput = vector<array<int, 3>>;

// 返回的一边不能空、不能是全部点，跨两边的边权和要等于答案。
static void check_cut(int n, const CutInput& e, int expected)
{
  auto [value, side] = global_min_cut(n, e);
  CHECK(value == expected);
  vector<int> in(n + 1);
  for (int u : side)
  {
    CHECK(1 <= u && u <= n && !in[u]);
    in[u] = 1;
  }
  CHECK(!side.empty() && ssize(side) < n);
  int s = 0;
  for (auto [u, v, c] : e)
    if (in[u] != in[v]) s += c;
  CHECK(s == expected);
}

// 枚举 n 号点之外的点选哪些，算出每种分法的代价。
static int cut_by_subsets(int n, const CutInput& e)
{
  int best = inf;
  for (int s = 1; s < 1LL << (n - 1); ++s)
  {
    int x = 0;
    for (auto [u, v, c] : e)
      if ((s >> (u - 1) & 1) != (s >> (v - 1) & 1)) x += c;
    best = min(best, x);
  }
  return best;
}

// 固定 1 号点，对其余每个点做一次最朴素的增广，取最小的最大流。
static int cut_by_flows(int n, const CutInput& e)
{
  int best = inf;
  for (int t = 2; t <= n; ++t)
  {
    vector g(n + 1, vector<int>(n + 1));
    for (auto [u, v, c] : e) g[u][v] += c, g[v][u] += c;
    int flow = 0;
    while (true)
    {
      vector<int> from(n + 1), q{1};
      from[1] = 1;
      for (int i = 0; i < ssize(q); ++i)
        for (int v = 1; v <= n; ++v)
          if (!from[v] && g[q[i]][v]) from[v] = q[i], q.push_back(v);
      if (!from[t]) break;
      int x = inf;
      for (int v = t; v != 1; v = from[v]) x = min(x, g[from[v]][v]);
      for (int v = t; v != 1; v = from[v]) g[from[v]][v] -= x, g[v][from[v]] += x;
      flow += x;
    }
    best = min(best, flow);
  }
  return best;
}

void test()
{
  // 一个点分不成两边。
  CHECK(global_min_cut(1, {}) == pair{inf, vector<int>{}});
  CHECK(global_min_cut(1, {{1, 1, 5}}) == pair{inf, vector<int>{}});
  check_cut(2, {}, 0);
  check_cut(2, {{1, 2, 3}, {2, 1, 4}, {1, 1, 9}}, 7);
  check_cut(4, {{1, 2, 5}, {3, 4, 5}}, 0);
  check_cut(4, {{1, 2, 5}, {2, 3, 1}, {3, 4, 5}, {4, 1, 2}}, 3);
  // 环上每条边都一样，每轮只能合并一对点。
  CutInput ring;
  for (int i = 1; i <= 100; ++i) ring.push_back({i, i % 100 + 1, 1000000000});
  check_cut(100, ring, 2000000000);
  // 边权都是 1 的长环，要排将近 n 轮。
  ring.clear();
  for (int i = 1; i <= 300; ++i) ring.push_back({i, i % 300 + 1, 1});
  check_cut(300, ring, 2);
  // 边权 10 的 9 次方的完全图，割开一个点最省，答案超过 32 位。
  CutInput full;
  for (int u = 1; u <= 200; ++u)
    for (int v = 1; v < u; ++v) full.push_back({u, v, 1000000000});
  check_cut(200, full, 199000000000);
  // 星形图，割掉最轻的一条边。
  CutInput star;
  for (int u = 2; u <= 200; ++u) star.push_back({1, u, 1000000000 - u});
  check_cut(200, star, 999999800);
  // 两个完全图之间只有两条边。
  CutInput pairs{{1, 21, 1}, {2, 22, 1}};
  for (int u = 1; u <= 40; ++u)
    for (int v = 1; v < u; ++v)
      if ((u > 20) == (v > 20)) pairs.push_back({u, v, 1});
  check_cut(40, pairs, 2);

  stress("graph_global_min_cut_small",
         [](mt19937_64& rng)
         {
           int n = rnd(rng, 2, 9), m = rnd(rng, 0, 20), top = rnd(rng, 0, 2);
           top = top == 0 ? 1 : top == 1 ? 10 : 1000000000;
           CutInput e;
           for (int i = 0; i < m; ++i)
             e.push_back({rnd(rng, 1, n), rnd(rng, 1, n), rnd(rng, 0, top)});
           record_case(n, e);
           check_cut(n, e, cut_by_subsets(n, e));
         });
  stress("graph_global_min_cut_medium",
         [](mt19937_64& rng)
         {
           int n = rnd(rng, 10, 20), kind = rnd(rng, 0, 2);
           CutInput e;
           // 先连成环保证连通，再加随机边或只在邻近的点之间加边。
           for (int i = 1; i <= n; ++i) e.push_back({i, i % n + 1, rnd(rng, 1, 20)});
           for (int i = 0; i < 2 * n; ++i)
           {
             int u = rnd(rng, 1, n);
             int v = kind ? min(n, u + rnd(rng, 0, 3)) : rnd(rng, 1, n);
             e.push_back({u, v, kind == 2 ? 1 : rnd(rng, 1, 20)});
           }
           record_case(n, e);
           check_cut(n, e, cut_by_flows(n, e));
         });
}
