#include "tests/test.hpp"
#include "algo/graph/general_matching.hpp"
using Edges = vector<array<int, 2>>;

// 检查搭档互相对应、确实有边、数量等于 size。
static void valid(int n, const Edges& e, const GeneralMatching& f)
{
  CHECK(ssize(f.mate) == n + 1 && ssize(f.spare) == n + 1);
  set<array<int, 2>> has;
  for (auto [u, v] : e) has.insert({u, v}), has.insert({v, u});
  int used = 0;
  for (int u = 1; u <= n; ++u)
  {
    int v = f.mate[u];
    if (!v) continue;
    CHECK(1 <= v && v <= n && u != v && f.mate[v] == u && has.count({u, v}));
    ++used;
  }
  CHECK(used == 2 * f.size);
}

// 小图：枚举点集，best[s] 是只用 s 里的点最多能配几对。
static void check_small(int n, const Edges& e)
{
  vector<int> adj(n), best(1LL << n);
  for (auto [u, v] : e)
    if (u != v) adj[u - 1] |= 1LL << (v - 1), adj[v - 1] |= 1LL << (u - 1);
  for (int s = 1; s < ssize(best); ++s)
  {
    int u = countr_zero((u64)s), t = s & (s - 1);
    best[s] = best[t];
    for (int v = 0; v < n; ++v)
      if (t & adj[u] & (1LL << v)) best[s] = max(best[s], best[t ^ (1LL << v)] + 1);
  }
  GeneralMatching f(n, e);
  valid(n, e, f);
  int all = ssize(best) - 1;
  CHECK(f.size == best[all]);
  for (int v = 1; v <= n; ++v)
    CHECK(!!f.spare[v] == (best[all ^ (1LL << (v - 1))] == best[all]));
}

static void brute(mt19937_64& rng)
{
  int n = rnd(rng, 0, 9);
  Edges e;
  if (n)
    for (int i = rnd(rng, 0, rnd(rng, 0, 1) ? 12 : 30); i; --i)
      e.push_back({rnd(rng, 1, n), rnd(rng, 1, n)});
  record_case(n, e);
  check_small(n, e);
}

// 中等图：删去任意点集 A，奇数大小的连通块有 c 个，
// 则匹配数不超过 (n+|A|-c)/2。取到等号就证明匹配最大。
static void certificate(mt19937_64& rng)
{
  int n = rnd(rng, 1, 120), kind = rnd(rng, 0, 4);
  Edges e;
  if (kind == 0)
    for (int i = rnd(rng, 0, 2 * n); i; --i)
      e.push_back({rnd(rng, 1, n), rnd(rng, 1, n)});
  if (kind == 1)
    for (int i = rnd(rng, 0, 2 * n); i; --i)
    {
      int u = rnd(rng, 1, n);
      e.push_back({u, min(n, u + rnd(rng, 1, 4))});
    }
  // 奇环串成的树：每次从旧点长出一个奇环，或长出一条边。
  if (kind == 2)
    for (int k = 1; k < n;)
    {
      int s = rnd(rng, 1, k), len = 2 * rnd(rng, 0, 3), last = s;
      if (!len) e.push_back({s, ++k});
      for (int i = 0; i < len && k < n; ++i) e.push_back({last, ++k}), last = k;
      if (last != s) e.push_back({last, s});
    }
  // 长链加少量弦，增广路长，花套花。
  if (kind == 3)
  {
    for (int i = 1; i < n; ++i) e.push_back({i, i + 1});
    for (int i = rnd(rng, 0, n / 4); i; --i)
      e.push_back({rnd(rng, 1, n), rnd(rng, 1, n)});
  }
  // 层层嵌套的奇环：每次在最外圈的两头之间再套两个点。
  if (kind == 4)
    for (int x = 1, l = 1, r = 1; x + 2 <= n; x += 2)
    {
      e.push_back({rnd(rng, 0, 1) ? l : r, x + 1});
      e.push_back({x + 1, x + 2});
      e.push_back({x + 2, rnd(rng, 0, 1) ? l : r});
      l = x + 1, r = x + 2;
      if (!rnd(rng, 0, 5)) l = r = rnd(rng, 1, x);
    }
  vector<int> p(n + 1);
  iota(p.begin(), p.end(), 0);
  shuffle(p.begin() + 1, p.end(), rng);
  for (auto& [u, v] : e) u = p[u], v = p[v];
  shuffle(e.begin(), e.end(), rng);
  record_case(n, e);
  GeneralMatching f(n, e);
  valid(n, e, f);
  vector<vector<int>> g(n + 1);
  for (auto [u, v] : e) g[u].push_back(v), g[v].push_back(u);
  vector<char> vis(n + 1);
  int cut = 0, odd = 0;
  for (int u = 1; u <= n; ++u)
    if (!f.spare[u] && ranges::any_of(g[u], [&](int v) { return f.spare[v]; }))
      vis[u] = 1, ++cut;
  for (int s = 1; s <= n; ++s)
  {
    if (vis[s]) continue;
    vector<int> q{s};
    vis[s] = 1;
    for (int j = 0; j < ssize(q); ++j)
      for (int v : g[q[j]])
        if (!vis[v]) vis[v] = 1, q.push_back(v);
    odd += ssize(q) % 2;
  }
  CHECK(2 * f.size == n + cut - odd);
}

// 五个点以内的全部简单图，边的先后和方向随机。
static void exhaustive()
{
  mt19937_64 rng(1);
  for (int n = 1; n <= 5; ++n)
    for (int s = 0; s < 1LL << (n * (n - 1) / 2); ++s)
    {
      Edges e;
      int i = 0;
      for (int u = 1; u <= n; ++u)
        for (int v = 1; v < u; ++v)
          if (s >> i++ & 1) e.push_back(rng() & 1 ? array{u, v} : array{v, u});
      shuffle(e.begin(), e.end(), rng);
      check_small(n, e);
    }
}

// 很长的增广路：贪心先配中间，两端空着，要把整条链反选。
// tri 为真时每对选中的边旁边再搭一个三角形，路上全是奇环。
static void long_path(int n, bool tri)
{
  Edges e;
  for (int i = 2; i < n; i += 2) e.push_back({i, i + 1});
  for (int i = 1; i < n; i += 2) e.push_back({i, i + 1});
  for (int i = 1; tri && i + 2 < n; i += 2) e.push_back({i, i + 2});
  GeneralMatching f(n, e);
  valid(n, e, f);
  CHECK(f.size == n / 2 && !count(f.spare.begin() + 1, f.spare.end(), 1));
}

void test()
{
  CHECK(GeneralMatching(0, {}).size == 0);
  CHECK(GeneralMatching(1, {}).spare[1]);
  // 自环不能用，重边不影响。
  CHECK(GeneralMatching(1, {{1, 1}, {1, 1}}).size == 0);
  CHECK(GeneralMatching(2, {{1, 2}, {2, 1}, {1, 2}}).size == 1);
  // 五元环配两对，任何一个点都可以轮空。
  GeneralMatching ring(5, {{1, 2}, {2, 3}, {3, 4}, {4, 5}, {5, 1}});
  CHECK(ring.size == 2 && count(ring.spare.begin(), ring.spare.end(), 1) == 5);
  // 星形只能配一对，中心一定要用。
  GeneralMatching star(4, {{1, 2}, {1, 3}, {1, 4}});
  CHECK(star.size == 1 && !star.spare[1] && star.spare[2] && star.spare[3] &&
        star.spare[4]);
  // 贪心先配中间，增广路要穿过三角形。
  CHECK(GeneralMatching(6, {{2, 3}, {4, 5}, {1, 2}, {3, 4}, {3, 5}, {4, 6}}).size == 3);
  // 完全图。
  for (int n : {6, 7})
  {
    Edges e;
    for (int u = 1; u <= n; ++u)
      for (int v = 1; v < u; ++v) e.push_back({u, v});
    CHECK(GeneralMatching(n, e).size == 3);
  }
  exhaustive();
  long_path(100000, false);
  long_path(100000, true);
  stress("graph_general_matching", brute);
  stress("graph_general_matching_certificate", certificate);
}
