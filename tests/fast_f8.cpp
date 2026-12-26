#include "tests/test.hpp"
#include "algo/graph/difference_constraints.hpp"
#include "algo/graph/dijkstra.hpp"
#include "algo/graph/distances.hpp"
#include "algo/graph/layered_paths.hpp"
#include "algo/graph/segment_graph.hpp"
#include "algo/graph/signed_paths.hpp"
#include "algo/graph/sparse_graph.hpp"
#include "algo/graph/spfa.hpp"

// 两份同名，优化版放进命名空间才能互相对拍。正常版要先包含。
namespace fast
{
#include "algo/graph/sparse_graph_fast.hpp"
} // namespace fast

// 检查路线合法，返回整棵树的边权和。e[i] 是第 i 条边。
int tree_weight(const auto& p, const vector<array<int, 3>>& e, int s, bool both)
{
  int n = ssize(p.dist) - 1, sum = 0;
  vector<int> pos(n + 1, -1);
  for (int i = 0; i < ssize(p.order); ++i)
  {
    CHECK(pos[p.order[i]] < 0);
    pos[p.order[i]] = i;
    if (i) CHECK(p.dist[p.order[i - 1]] <= p.dist[p.order[i]]);
  }
  CHECK(p.order[0] == s);
  for (int v = 1; v <= n; ++v)
  {
    CHECK((pos[v] >= 0) == (p.dist[v] != inf));
    if (v == s || pos[v] < 0)
    {
      CHECK(!p.parent[v] && !p.edge[v]);
      continue;
    }
    auto [a, b, w] = e[p.edge[v]];
    int u = p.parent[v];
    CHECK((a == u && b == v) || (both && a == v && b == u));
    CHECK(pos[u] < pos[v] && p.dist[u] + w == p.dist[v]);
    sum += w;
  }
  return sum;
}

// 每用一张券，从上一层沿所有免费边转移，再求多源最短路。
vector<int> layers(const WeightedGraph& g, int s, int k)
{
  auto d = distances(g, s);
  for (int i = 0; i < k; ++i)
  {
    auto next = d;
    for (int u = 1; u < ssize(g); ++u)
      for (auto e : g[u]) next[e.to] = min(next[e.to], d[u]);
    if (next == d) break;
    d = distances(g, 0, move(next));
  }
  return d;
}

optional<vector<int>> reference_assignment(int n, const vector<array<int, 3>>& e,
                                           int base)
{
  vector<int> x(n + 1, base);
  x[0] = 0;
  for (int i = 0; i < n; ++i)
  {
    bool changed = false;
    for (auto [u, v, w] : e)
      if (x[v] < x[u] + w) x[v] = x[u] + w, changed = true;
    if (!changed) return x;
    if (i + 1 == n) return nullopt;
  }
  return x;
}

void test()
{
  stress("fast_nonnegative_paths",
         [](auto& rng)
         {
           int n = rnd(rng, 1, 25), m = rnd(rng, 0, 3 * n), s = rnd(rng, 1, n);
           int top = array{0, 1, 3, 20, 1000000000}[rnd(rng, 0, 4)];
           bool both = rnd(rng, 0, 1);
           WeightedGraph g(n + 1);
           vector<array<int, 3>> e(1);
           for (int i = 1; i <= m; ++i)
           {
             int u = rnd(rng, 1, n), v = rnd(rng, 1, n), w = rnd(rng, 0, top);
             e.push_back({u, v, w});
             g[u].push_back({v, w, i});
             if (both) g[v].push_back({u, w, i});
           }
           int k = rnd(rng, 0, rnd(rng, 0, 1) ? 3 : n + 2);
           record_case(n, s, k, both, e);
           auto a = dijkstra(g, s);
           CHECK(a.dist == distances(g, s));
           tree_weight(a, e, s, both);
           CHECK(free_edge_paths(g, s, k) == layers(g, s, k));
         });
  stress("fast_signed_paths",
         [](auto& rng)
         {
           int n = rnd(rng, 1, 25), m = rnd(rng, 0, rnd(rng, 0, 1) ? 2 * n : 300);
           int s = rnd(rng, 0, n), top = rnd(rng, 0, 1) ? 5 : 500000000;
           bool wild = !rnd(rng, 0, 3);
           // 边权 = 非负数 + 两端的高度差，保证没有负环。
           vector<int> h(n + 1);
           for (int& x : h) x = rnd(rng, 0, top);
           vector<array<int, 3>> e;
           WeightedGraph g(n + 1);
           for (int i = 0; i < m; ++i)
           {
             int u = rnd(rng, 1, n), v = rnd(rng, 1, n);
             int w = rnd(rng, 0, top) + h[v] - h[u];
             if (wild && !rnd(rng, 0, 9)) w = rnd(rng, -2 * top, 2 * top);
             e.push_back({u, v, w});
             g[u].push_back({v, w});
           }
           record_case(n, s, e);
           auto want = bellman_ford(n, e, s);
           CHECK(spfa(g, s) == want);
         });
  stress("fast_signed_chain",
         [](auto& rng)
         {
           // 长链倒着给边，再随机接一条可能成环的边。
           int n = rnd(rng, 1, 200), top = rnd(rng, 0, 1) ? 1 : 1000000000;
           vector<array<int, 3>> e;
           for (int i = 1; i < n; ++i) e.push_back({i, i + 1, -rnd(rng, 0, top)});
           if (rnd(rng, 0, 1)) ranges::reverse(e);
           if (rnd(rng, 0, 1))
             e.push_back({rnd(rng, 1, n), rnd(rng, 1, n), rnd(rng, 0, n * top)});
           WeightedGraph g(n + 1);
           for (auto [u, v, w] : e) g[u].push_back({v, w});
           int s = rnd(rng, 0, 1);
           record_case(n, s, e);
           auto want = bellman_ford(n, e, s);
           CHECK(spfa(g, s) == want);
         });
  stress("fast_difference_constraints",
         [](auto& rng)
         {
           int n = rnd(rng, 0, 30), m = n ? rnd(rng, 0, 3 * n) : 0;
           int top = rnd(rng, 0, 1) ? 3 : 1000000000, base = rnd(rng, -top, top);
           // 同一层内只用 w = 0，层号变大时才用正数，通常有解。
           int layers = rnd(rng, 1, 8);
           bool wild = !rnd(rng, 0, 2);
           vector<int> c(n + 1);
           for (int& x : c) x = rnd(rng, 1, layers);
           vector<array<int, 3>> e;
           for (int i = 0; i < m; ++i)
           {
             int u = rnd(rng, 1, n), v = rnd(rng, 1, n), w = rnd(rng, 0, top);
             if (c[u] > c[v]) swap(u, v);
             if (c[u] == c[v] && !(wild && !rnd(rng, 0, 9))) w = 0;
             e.push_back({u, v, w});
           }
           record_case(n, base, e);
           CHECK(least_assignment(n, e, base) == reference_assignment(n, e, base));
         });
  stress("fast_larger",
         [](auto& rng)
         {
           if (rnd(rng, 0, 2)) return;
           int n = rnd(rng, 200, 600), m = rnd(rng, n, 4 * n), s = rnd(rng, 1, n);
           int top = array{1, 20, 1000000000}[rnd(rng, 0, 2)];
           int far = rnd(rng, 0, 1) ? n : 10, neg = rnd(rng, 0, 2);
           WeightedGraph g(n + 1), sg(n + 1);
           vector<array<int, 3>> e(1), se, ce;
           vector<int> h(n + 1);
           for (int& x : h) x = rnd(rng, 0, top);
           for (int i = 1; i <= m; ++i)
           {
             int u = rnd(rng, 1, n), w = rnd(rng, 0, top);
             int v = rnd(rng, max(1LL, u - far), min(n, u + far));
             e.push_back({u, v, w});
             g[u].push_back({v, w, i});
             g[v].push_back({u, w, i});
             // neg 为 0 时可能有负环，否则一定没有。
             int c = w + h[v] - h[u] - (!neg && !rnd(rng, 0, m / 2) ? top : 0);
             se.push_back({u, v, c});
             sg[u].push_back({v, c});
             // 相邻三个编号一组，组内只用 w = 0，可以互相成环。
             if (u > v && u / 3 != v / 3) swap(u, v);
             ce.push_back({u, v, u / 3 == v / 3 ? 0 : w});
           }
           record_case(n, s, e, se);
           auto a = dijkstra(g, s);
           CHECK(a.dist == distances(g, s));
           tree_weight(a, e, s, true);
           for (int k : {0LL, rnd(rng, 1, 5), n - rnd(rng, 0, 5)})
             CHECK(free_edge_paths(g, s, k) == layers(g, s, k));
           for (int t : {0LL, s})
           {
             auto want = bellman_ford(n, se, t);
             CHECK(want == spfa(sg, t));
           }
           CHECK(least_assignment(n, ce, 1) == reference_assignment(n, ce, 1));
         });
  // 没有点的图。
  CHECK(dijkstra(WeightedGraph(1), 1).order.empty());
  CHECK(free_edge_paths(WeightedGraph(1), 1, 2) == vector<int>{inf});
  // 长链测少量券，小链另测券数接近点数和极大券数。
  for (int n : {400, 80000})
  {
    WeightedGraph g(n + 1);
    for (int i = 1; i < n; ++i) g[i].push_back({i + 1, 1});
    vector<int> coupons{0, 1, 5};
    if (n == 400) coupons.insert(coupons.end(), {n - 5, n - 2, n - 1, LLONG_MAX});
    for (int k : coupons)
    {
      auto d = free_edge_paths(g, 1, k);
      for (int i = 1; i <= n; ++i) CHECK(d[i] == max(0LL, i - 1 - k));
    }
  }
  CHECK(*bellman_ford(0, {}, 0) == vector<int>{inf});
  CHECK(*spfa(WeightedGraph(1), 0) == vector<int>{inf});
  CHECK(SegmentGraph(0).g.size() == 1);
  CHECK(fast::SparseGraph(0).g.size() == 1);
  // 小规模全部枚举：每个区间恰好盖住 l..r，不多也不少。
  for (int n = 1; n <= 20; ++n)
    for (int l = 1; l <= n; ++l)
      for (int r = l; r <= n; ++r)
      {
        auto same = [&](const WeightedGraph& g, bool rev)
        {
          // rev 时把边反过来，看哪些点能走到 1。
          WeightedGraph t(g.size());
          for (int u = 1; u < ssize(g); ++u)
            for (auto [v, w, id] : g[u])
              if (rev) t[v].push_back({u, w});
              else t[u].push_back({v, w});
          auto d = distances(t, 1);
          for (int v = 2; v <= n; ++v) CHECK(d[v] == (l <= v && v <= r ? 1 : inf));
        };
        SegmentGraph a(n), b(n);
        a.add(1, 1, l, r, 1);
        b.add(l, r, 1, 1, 1);
        same(a.g, false);
        same(b.g, true);
        fast::SparseGraph c(n), d(n);
        c.add(1, 1, l, r, 1);
        d.add(l, r, 1, 1, 1);
        same(c.g, false);
        same(d.g, true);
      }
  stress("fast_range_graphs",
         [](auto& rng)
         {
           // 块长在 n = 2、8、128 处变化，小 n 多测，偶尔测大的。
           int n = rnd(rng, 0, 9) ? rnd(rng, 1, 40) : rnd(rng, 120, 140);
           int q = rnd(rng, 0, 12), top = rnd(rng, 0, 1) ? 3 : 1000000000;
           SegmentGraph a(n);
           WeightedGraph direct(n + 1);
           SparseGraph c(n);
           fast::SparseGraph d(n);
           vector<array<int, 5>> ops;
           auto range = [&]
           {
             int l = rnd(rng, 1, n), r = rnd(rng, 1, n);
             // 一部分短区间，一部分整段。
             if (!rnd(rng, 0, 2)) r = min(n, l + rnd(rng, 0, 3));
             if (!rnd(rng, 0, 9)) l = 1, r = n;
             if (l > r) swap(l, r);
             return pair(l, r);
           };
           for (int i = 0; i < q; ++i)
           {
             auto [l, r] = range();
             auto [x, y] = range();
             int w = rnd(rng, 0, top), op = rnd(rng, 0, 3);
             if (op == 0) r = l, a.to_range(l, x, y, w);
             else if (op == 1) y = x, a.from_range(l, r, x, w);
             else a.add(l, r, x, y, w);
             for (int u = l; u <= r; ++u)
               for (int v = x; v <= y; ++v) direct[u].push_back({v, w});
             c.add(l, r, x, y, w);
             d.add(l, r, x, y, w);
             ops.push_back({l, r, x, y, w});
           }
           // 空区间不连边。
           a.add(2, 1, 1, n, 0);
           a.to_range(1, 2, 1, 0);
           a.from_range(2, 1, 1, 0);
           record_case(n, ops);
           for (int t = 0; t < 3; ++t)
           {
             int s = t || !q ? rnd(rng, 1, n) : ops[0][0];
             auto cut = [&](const WeightedGraph& g)
             {
               auto x = distances(g, s);
               x.resize(n + 1);
               return x;
             };
             auto want = cut(direct);
             CHECK(cut(a.g) == want);
             CHECK(cut(c.g) == want);
             CHECK(cut(d.g) == want);
           }
         });
}
