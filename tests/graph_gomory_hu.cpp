#include "tests/test.hpp"
#include "algo/graph/gomory_hu.hpp"
using TreeInput = vector<array<int, 3>>;

// 表要对称，树要有 n-1 条边，树上路径的最小边要等于表里的值。
static void check_tree(int n, const GomoryHu& h)
{
  CHECK(ssize(h.tree) == n - 1);
  vector<vector<array<int, 2>>> g(n + 1);
  for (int i = 0; i < n - 1; ++i)
  {
    auto [u, p, z] = h.tree[i];
    CHECK(u == i + 2 && 1 <= p && p < u);
    g[u].push_back({p, z});
    g[p].push_back({u, z});
  }
  for (int s = 1; s <= n; ++s)
  {
    vector<int> low(n + 1, -1), q{s};
    low[s] = inf;
    for (int i = 0; i < ssize(q); ++i)
      for (auto [v, z] : g[q[i]])
        if (low[v] < 0) low[v] = min(low[q[i]], z), q.push_back(v);
    for (int t = 1; t <= n; ++t) CHECK(h.cut[s][t] == low[t] && h.cut[t][s] == low[t]);
  }
}

// 枚举所有分法，更新每一对被分开的点。
static vector<vector<int>> cuts_by_subsets(int n, const TreeInput& e)
{
  vector a(n + 1, vector<int>(n + 1, inf));
  for (int s = 0; s < 1LL << n; ++s)
  {
    auto in = [&](int u) { return s >> (u - 1) & 1; };
    int x = 0;
    for (auto [u, v, c] : e)
      if (in(u) != in(v)) x += c;
    for (int u = 1; u <= n; ++u)
      for (int v = 1; v <= n; ++v)
        if (in(u) != in(v)) a[u][v] = min(a[u][v], x);
  }
  return a;
}

// 最朴素的增广：每次找一条最短的增广路。
static int plain_flow(int n, const TreeInput& e, int s, int t)
{
  vector g(n + 1, vector<int>(n + 1));
  for (auto [u, v, c] : e) g[u][v] += c, g[v][u] += c;
  for (int flow = 0;;)
  {
    vector<int> from(n + 1), q{s};
    from[s] = s;
    for (int i = 0; i < ssize(q); ++i)
      for (int v = 1; v <= n; ++v)
        if (!from[v] && g[q[i]][v]) from[v] = q[i], q.push_back(v);
    if (!from[t]) return flow;
    int x = inf;
    for (int v = t; v != s; v = from[v]) x = min(x, g[from[v]][v]);
    for (int v = t; v != s; v = from[v]) g[from[v]][v] -= x, g[v][from[v]] += x;
    flow += x;
  }
}

void test()
{
  {
    GomoryHu h(1, {{1, 1, 3}});
    CHECK(h.tree.empty() && h.cut[1][1] == inf);
  }
  {
    // 没有边，任意两点的最小割都是 0。
    GomoryHu h(3, {});
    check_tree(3, h);
    CHECK(h.cut[1][2] == 0 && h.cut[2][3] == 0 && h.cut[1][3] == 0);
  }
  {
    // 重边相加，自环不算。
    GomoryHu h(2, {{1, 2, 3}, {2, 1, 4}, {2, 2, 9}});
    CHECK(h.cut[1][2] == 7);
  }
  {
    // 每条边一样的环，任意两点都要割两条。
    TreeInput e;
    for (int i = 1; i <= 50; ++i) e.push_back({i, i % 50 + 1, 1000000000});
    GomoryHu h(50, e);
    check_tree(50, h);
    for (int u = 1; u <= 50; ++u)
      for (int v = 1; v < u; ++v) CHECK(h.cut[u][v] == 2000000000);
  }
  {
    // 边权 10 的 9 次方的完全图，任意两点的最小割都是割开一个点。
    TreeInput e;
    for (int u = 1; u <= 60; ++u)
      for (int v = 1; v < u; ++v) e.push_back({u, v, 1000000000});
    GomoryHu h(60, e);
    check_tree(60, h);
    for (int u = 1; u <= 60; ++u)
      for (int v = 1; v < u; ++v) CHECK(h.cut[u][v] == 59000000000);
  }
  // 图本身是一棵树或一条链时，最小割就是路上最轻的边。
  stress("graph_gomory_hu_tree",
         [](mt19937_64& rng)
         {
           int n = rnd(rng, 1, 30), chain = rnd(rng, 0, 1);
           vector<int> id(n + 1);
           iota(id.begin(), id.end(), 0);
           shuffle(id.begin() + 1, id.end(), rng);
           TreeInput e;
           vector a(n + 1, vector<int>(n + 1, inf));
           for (int i = 2; i <= n; ++i)
           {
             int p = id[chain ? i - 1 : rnd(rng, 1, i - 1)], u = id[i];
             int c = rnd(rng, 0, 1000000000);
             e.push_back({u, p, c});
             for (int j = 1; j < i; ++j) a[u][id[j]] = a[id[j]][u] = min(c, a[p][id[j]]);
           }
           shuffle(e.begin(), e.end(), rng);
           record_case(n, e);
           GomoryHu h(n, e);
           check_tree(n, h);
           CHECK(h.cut == a);
         });
  stress("graph_gomory_hu_small",
         [](mt19937_64& rng)
         {
           int n = rnd(rng, 1, 7), m = rnd(rng, 0, 14), kind = rnd(rng, 0, 2);
           int top = kind == 0 ? 1 : kind == 1 ? 10 : 1000000000;
           TreeInput e;
           for (int i = 0; i < m; ++i)
             e.push_back({rnd(rng, 1, n), rnd(rng, 1, n), rnd(rng, 0, top)});
           record_case(n, e);
           GomoryHu h(n, e);
           check_tree(n, h);
           CHECK(h.cut == cuts_by_subsets(n, e));
         });
  stress("graph_gomory_hu_medium",
         [](mt19937_64& rng)
         {
           int n = rnd(rng, 8, 25), m = rnd(rng, n, 4 * n), near = rnd(rng, 0, 1);
           TreeInput e;
           for (int i = 0; i < m; ++i)
           {
             int u = rnd(rng, 1, n);
             int v = near ? min(n, u + rnd(rng, 0, 3)) : rnd(rng, 1, n);
             e.push_back({u, v, rnd(rng, 1, 20)});
           }
           record_case(n, e);
           GomoryHu h(n, e);
           check_tree(n, h);
           for (int i = 0; i < 10; ++i)
           {
             int s = rnd(rng, 1, n), t = rnd(rng, 1, n);
             if (s != t) CHECK(h.cut[s][t] == plain_flow(n, e, s, t));
           }
         });
}
