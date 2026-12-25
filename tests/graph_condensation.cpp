#include "tests/test.hpp"
#include "algo/graph/scc_ids.hpp"
#include "algo/graph/scc.hpp"
#include "algo/graph/difference_constraints.hpp"
#include "algo/graph/minimum_ones.hpp"

using Adj = vector<vector<int>>;
using Rules = vector<array<int, 3>>;

static void verify_scc(const Adj& g)
{
  int n = ssize(g) - 1;
  Scc s(g);
  vector<int> cur(n + 1);
  Scc streamed(n,
               [&](int u)
               {
                 CHECK(u >= 1 && u <= n && cur[u] <= ssize(g[u]));
                 int i = cur[u]++;
                 return i == ssize(g[u]) ? 0LL : g[u][i];
               });
  CHECK(s.id == streamed.id && s.count == streamed.count);
  auto [count, id] = scc_ids(n, [&, pos = vector<int>(n + 1)](int u) mutable
                             { return pos[u] == ssize(g[u]) ? 0LL : g[u][pos[u]++]; });
  CHECK(count == s.count && ranges::equal(s.id, id));
  CHECK(ssize(s.id) == n + 1 && s.id[0] == 0);
  vector<u64> reach(n + 1);
  Adj dag(s.count + 1);
  for (int u = 1; u <= n; ++u)
  {
    CHECK(cur[u] == 1 + ssize(g[u]));
    CHECK(1 <= s.id[u] && s.id[u] <= s.count);
    reach[u] |= 1ULL << u;
    for (int v : g[u])
    {
      reach[u] |= 1ULL << v;
      CHECK(s.id[u] >= s.id[v]);
      if (s.id[u] > s.id[v]) dag[s.id[u]].push_back(s.id[v]);
    }
  }
  CHECK(s.condensation(g) == dag);
  for (int k = 1; k <= n; ++k)
    for (int u = 1; u <= n; ++u)
      if (reach[u] >> k & 1) reach[u] |= reach[k];
  int classes = 0;
  for (int u = 1; u <= n; ++u)
  {
    bool first = true;
    for (int v = 1; v <= n; ++v)
    {
      bool same = (reach[u] >> v & 1) && (reach[v] >> u & 1);
      CHECK(same == (s.id[u] == s.id[v]));
      if (same && v < u) first = false;
    }
    classes += first;
  }
  CHECK(classes == s.count);
}

static optional<vector<int>> brute_assignment(int n, const Rules& edges, int base)
{
  vector<vector<int>> f(n + 1, vector<int>(n + 1, -1));
  for (int u = 1; u <= n; ++u) f[u][u] = 0;
  for (auto [u, v, w] : edges) f[u][v] = max(f[u][v], w);
  for (int k = 1; k <= n; ++k)
  {
    if (f[k][k] > 0) return nullopt;
    for (int u = 1; u <= n; ++u)
      for (int v = 1; v <= n; ++v)
        if (f[u][k] >= 0 && f[k][v] >= 0) f[u][v] = max(f[u][v], f[u][k] + f[k][v]);
  }
  vector<int> x(n + 1);
  for (int v = 1; v <= n; ++v)
  {
    x[v] = base;
    for (int u = 1; u <= n; ++u) x[v] = max(x[v], base + f[u][v]);
  }
  return x;
}

static optional<vector<int>> brute_bits(int n, const Rules& limits)
{
  optional<vector<int>> best;
  int cnt = n + 1;
  for (int mask = 0; mask < (1LL << n); ++mask)
  {
    int now = popcount(static_cast<u64>(mask));
    if (now > cnt) continue;
    bool ok = true;
    for (auto [l, r, k] : limits)
      if (popcount((mask >> (l - 1)) & ((1ULL << (r - l + 1)) - 1)) < k)
      {
        ok = false;
        break;
      }
    if (!ok) continue;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; ++i) a[i] = mask >> (i - 1) & 1;
    if (now < cnt || a < *best) best = a, cnt = now;
  }
  return best;
}

void test()
{
  verify_scc({{}, {2}, {3}, {2, 1}});
  for (int n : {0, 1, 127})
  {
    auto [c, id] = scc_ids(n,
                           [vis = vector<bool>(n + 1), n](int u) mutable
                           {
                             if (vis[u]) return 0LL;
                             vis[u] = true;
                             return u == n ? 1LL : u + 1;
                           });
    CHECK(c == (n > 0) && ranges::count(id, 1) == n);
  }
  // 4 个点全部有向简单图，允许自环。
  Adj g(5);
  for (int mask = 0; mask < 65536; ++mask)
  {
    for (auto& row : g) row.clear();
    for (int i = 0; i < 16; ++i)
      if (mask >> i & 1) g[i / 4 + 1].push_back(i % 4 + 1);
    verify_scc(g);
  }
  // 最先完成的子树仍可能通过较晚访问的兄弟结点与祖先同分量。
  verify_scc({{}, {2, 3}, {1}, {2, 2, 4}, {4}});
  verify_scc(Adj(1));
  CHECK(least_assignment(0, {}, -7) == vector<int>{0});
  CHECK(least_assignment(2, {{1, 2, 1000000000}}, -1000000000) ==
        vector<int>({0, -1000000000, 0}));
  CHECK(!least_assignment(2, {{1, 2, 0}, {2, 1, 1000000000}}, 1000000000));
  CHECK(minimum_ones(3, {{1, 2, LLONG_MIN}, {1, 3, 1}, {2, 3, 2}}) ==
        vector<int>({0, 0, 1, 1}));
  // 先做前缀最长路再统一向左补差会产生 110，第二条约束失效。
  CHECK(minimum_ones(3, {{1, 2, 2}, {2, 3, 2}}) == vector<int>({0, 1, 1, 1}));
  CHECK(minimum_ones(2, {{1, 1, 1}, {2, 2, 1}}) == vector<int>({0, 1, 1}));
  stress("graph_scc_stream",
         [](mt19937_64& rng)
         {
           int n = rnd(rng, 0, 32);
           Adj g(n + 1);
           for (int m = rnd(rng, 0, n * 6); m; --m)
             g[rnd(rng, 1, n)].push_back(rnd(rng, 1, n));
           record_case(g);
           verify_scc(g);
         });
  stress("graph_assignment_closure",
         [](mt19937_64& rng)
         {
           int n = rnd(rng, 1, 10), base = rnd(rng, -100, 100);
           Rules edges;
           for (int m = rnd(rng, 0, 3 * n); m; --m)
           {
             int u = rnd(rng, 1, n), v = rnd(rng, 1, n);
             edges.push_back({u, v, rnd(rng, 0, 1) ? rnd(rng, 0, 1000) : 0});
           }
           record_case(n, base, edges);
           CHECK(least_assignment(n, edges, base) == brute_assignment(n, edges, base));
         });
  stress("graph_zero_stack",
         [](mt19937_64& rng)
         {
           int n = rnd(rng, 0, 10);
           Rules limits;
           for (int m = rnd(rng, 0, 3 * n); m; --m)
           {
             int l = rnd(rng, 1, n), r = rnd(rng, l, n);
             limits.push_back({l, r, rnd(rng, -1, r - l + 1)});
           }
           record_case(n, limits);
           CHECK(minimum_ones(n, limits) == brute_bits(n, limits));
         });
}
