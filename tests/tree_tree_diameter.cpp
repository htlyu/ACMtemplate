#include "tests/test.hpp"
#include "algo/tree/tree_diameter.hpp"

using Edges = vector<array<int, 3>>;

// positive 为真表示边权都大于 0，此时中心也必须完全一致。
void check_diameter(int n, const Edges& edges, bool negative, bool positive)
{
  // 暴力：从每个点出发求到所有点的距离。
  vector<vector<pair<int, int>>> g(n + 1);
  map<pair<int, int>, int> weight;
  for (auto [u, v, w] : edges)
  {
    g[u].emplace_back(v, w);
    g[v].emplace_back(u, w);
    weight[{u, v}] = weight[{v, u}] = w;
  }
  int length = 0, radius = inf;
  vector<int> far(n + 1), center;
  for (int s = 1; s <= n; ++s)
  {
    auto dfs = [&](auto self, int u, int p, int d) -> void
    {
      far[s] = max(far[s], d);
      for (auto [v, w] : g[u])
        if (v != p) self(self, v, u, d + w);
    };
    dfs(dfs, s, 0, 0);
    length = max(length, far[s]);
    radius = min(radius, far[s]);
  }
  for (int s = 1; s <= n; ++s)
    if (far[s] == radius) center.push_back(s);

  TreeDiameter t(n, edges);
  CHECK(t.length == length);
  CHECK(!t.path.empty());
  int sum = 0;
  for (int i = 1; i < ssize(t.path); ++i)
  {
    CHECK(weight.count({t.path[i - 1], t.path[i]}));
    sum += weight[{t.path[i - 1], t.path[i]}];
  }
  CHECK(sum == length);
  CHECK(set<int>(t.path.begin(), t.path.end()).size() == t.path.size());
  if (negative) return;
  CHECK(t.radius == radius && !t.center.empty());
  for (int u : t.center) CHECK(far[u] == radius);
  // 有 0 边时，center 恰好是 path 上的全部中心，不多不少。
  vector<int> on_path;
  for (int u : t.path)
    if (far[u] == radius) on_path.push_back(u);
  CHECK(t.center == on_path);
  if (!positive) return;
  sort(t.center.begin(), t.center.end());
  CHECK(t.center == center);
}

void test()
{
  check_diameter(1, {}, false, true);
  check_diameter(2, {{2, 1, 5}}, false, true);
  check_diameter(2, {{1, 2, -5}}, true, false);
  check_diameter(3, {{1, 2, 0}, {2, 3, 0}}, false, false);
  TreeDiameter one(1, {});
  CHECK(one.length == 0 && one.radius == 0);
  CHECK(one.path == vector<int>{1} && one.center == vector<int>{1});

  // 很深的链，两个中心。
  int n = 200000;
  Edges chain;
  for (int i = 2; i <= n; ++i) chain.push_back({i - 1, i, 1000000000});
  TreeDiameter t(n, chain);
  sort(t.center.begin(), t.center.end());
  CHECK(t.length == (n - 1) * 1000000000 && ssize(t.path) == n);
  CHECK(t.center == vector<int>{n / 2, n / 2 + 1} && t.radius == n / 2 * 1000000000);

  // 边权全负时只取一个点。菊花图的中心是花心，有多条等长的直径。
  check_diameter(4, {{1, 2, -1000000000}, {1, 3, -1}, {3, 4, -2}}, true, false);
  check_diameter(5, {{5, 1, 7}, {2, 5, 7}, {5, 3, 7}, {4, 5, 7}}, false, true);
  // 直径要穿过负边，也要绕开负边。
  check_diameter(4, {{1, 2, 5}, {2, 3, -2}, {3, 4, 5}}, true, false);
  check_diameter(4, {{1, 2, 5}, {2, 3, -6}, {3, 4, 5}}, true, false);

  stress("tree_tree_diameter",
         [](mt19937_64& rng)
         {
           int n = rnd(rng, 1, 30), kind = rnd(rng, 0, 3), sign = rnd(rng, 0, 5);
           // 依次是：全 1、小正数、大正数、含 0、有负数、大的正负数。
           int lo = array{1, 1, 1, 0, -10, -1000000000}[sign];
           int hi = array{1, 3, 1000000000, 2, 10, 1000000000}[sign];
           vector<int> id(n + 1);
           iota(id.begin(), id.end(), 0);
           shuffle(id.begin() + 1, id.end(), rng);
           Edges edges;
           for (int i = 2; i <= n; ++i)
           {
             int p = rnd(rng, 1, i - 1);
             if (kind == 1) p = i - 1;
             if (kind == 2) p = 1;
             if (kind == 3) p = max(1LL, i - rnd(rng, 1, 3));
             int u = id[p], v = id[i];
             if (rnd(rng, 0, 1)) swap(u, v);
             edges.push_back({u, v, rnd(rng, lo, hi)});
           }
           shuffle(edges.begin(), edges.end(), rng);
           record_case(n, edges);
           check_diameter(n, edges, lo < 0, lo > 0);
         });
}
