#include "tests/test.hpp"
#include "algo/graph/directed_mst.hpp"

namespace
{
using Edges = vector<array<int, 3>>;

// 朴素朱刘算法，O(nm)，只求总权。无解返回 inf。
int chu_liu(int n, int root, Edges e)
{
  int res = 0;
  while (true)
  {
    vector<int> best(n + 1, inf), pre(n + 1), id(n + 1), vis(n + 1);
    for (auto [u, v, w] : e)
      if (u != v && w < best[v]) best[v] = w, pre[v] = u;
    best[root] = 0;
    int cnt = 0;
    for (int s = 1; s <= n; ++s)
    {
      if (best[s] == inf) return inf;
      res += best[s];
      int u = s;
      while (u != root && !id[u] && vis[u] != s) vis[u] = s, u = pre[u];
      if (u == root || id[u]) continue;
      for (++cnt; !id[u]; u = pre[u]) id[u] = cnt;
    }
    if (!cnt) return res;
    for (int s = 1; s <= n; ++s)
      if (!id[s]) id[s] = ++cnt;
    for (auto& [u, v, w] : e) w -= best[v], u = id[u], v = id[v];
    root = id[root];
    n = cnt;
  }
}

// 选出的边必须是一棵从 root 出发的树，权值和等于总权。
bool valid(int n, int root, const Edges& e, const vector<int>& id, int total)
{
  if (ssize(id) != n + 1 || id[root]) return false;
  int sum = 0;
  for (int v = 1; v <= n; ++v)
  {
    if (v == root) continue;
    if (id[v] < 1 || id[v] > ssize(e) || e[id[v] - 1][1] != v) return false;
    sum += e[id[v] - 1][2];
    int u = v;
    for (int step = 0; step < n && u != root; ++step) u = e[id[u] - 1][0];
    if (u != root) return false;
  }
  return sum == total;
}

// 枚举每个点选哪条入边。
int enumerate(int n, int root, const Edges& e)
{
  vector<int> id(n + 1);
  int res = inf;
  auto go = [&](auto&& self, int v, int sum) -> void
  {
    if (v > n)
    {
      if (valid(n, root, e, id, sum)) res = min(res, sum);
      return;
    }
    if (v == root) return self(self, v + 1, sum);
    for (int i = 1; i <= ssize(e); ++i)
      if (e[i - 1][1] == v) id[v] = i, self(self, v + 1, sum + e[i - 1][2]);
  };
  go(go, 1, 0);
  return res;
}

void compare(int n, int root, const Edges& e, int expected)
{
  auto [total, id] = directed_mst(n, e, root);
  CHECK(total == expected);
  CHECK(total == inf ? id.empty() : valid(n, root, e, id, total));
}

Edges random_edges(mt19937_64& rng, int n, int m)
{
  // 权值范围有大有小，小范围会出现大量相等的边。
  int kind = rnd(rng, 0, 4);
  int lo = array{0, 1, -5, 0, -1000000000}[kind],
      hi = array{0, 3, 5, 100, 1000000000}[kind];
  Edges e;
  for (int i = 0; i < m; ++i)
    e.push_back({rnd(rng, 1, n), rnd(rng, 1, n), rnd(rng, lo, hi)});
  return e;
}
} // namespace

void test()
{
  compare(1, 1, {}, 0);
  compare(1, 1, {{1, 1, -7}}, 0);
  compare(2, 1, {}, inf);
  compare(2, 1, {{2, 1, 3}, {2, 2, 1}}, inf);
  compare(2, 2, {{2, 1, 3}, {2, 1, -4}}, -4);
  // 2、3 成环，但从 1 走不进去。
  compare(3, 1, {{2, 3, 1}, {3, 2, 1}}, inf);
  compare(4, 1, {{1, 2, 10}, {2, 3, 1}, {3, 4, 1}, {4, 2, 1}, {1, 4, 11}}, 12);
  {
    // 层层套环的长链，检查大数据下不会太慢，也不会递归过深。
    int n = 100000;
    Edges e;
    for (int i = 2; i <= n; ++i)
    {
      e.push_back({i - 1, i, 1000000000});
      e.push_back({i, i - 1, i});
    }
    compare(n, 1, {}, inf);
    auto [total, id] = directed_mst(n, e, 1);
    CHECK(total == (n - 1) * 1000000000);
    for (int v = 2; v <= n; ++v) CHECK(id[v] == 2 * v - 3);
    // 只留向前的边，权全取最小的负数，根换到另一头就无解。
    Edges f;
    for (int i = 2; i <= n; ++i) f.push_back({i - 1, i, -1000000000});
    compare(n, n, f, inf);
    CHECK(directed_mst(n, f, 1).first == -(n - 1) * 1000000000);
  }
  stress("graph_directed_mst_small",
         [](mt19937_64& rng)
         {
           int n = rnd(rng, 1, 5), root = rnd(rng, 1, n);
           auto e = random_edges(rng, n, rnd(rng, 0, 14));
           record_case(n, root, e);
           compare(n, root, e, enumerate(n, root, e));
         });
  stress("graph_directed_mst_large",
         [](mt19937_64& rng)
         {
           int n = rnd(rng, 1, 40), root = rnd(rng, 1, n);
           auto e = random_edges(rng, n, rnd(rng, 0, 200));
           // 相邻点之间放便宜的回头边，会一层套一层地成环。
           // 1 类是长链，2 类按二进制分组，环的层数约 log n。
           int kind = rnd(rng, 0, 2);
           for (int i = 2; kind && i <= n; ++i)
           {
             int j = kind == 1 ? i - 1 : i - (i & -i) / 2;
             if (i == j) j = i - 1;
             e.push_back({j, i, rnd(rng, 0, 1000000000)});
             e.push_back({i, j, rnd(rng, -5, i)});
           }
           shuffle(e.begin(), e.end(), rng);
           // 一半的数据补上从根出发的贵边，保证有解。
           if (rnd(rng, 0, 1))
             for (int v = 1; v <= n; ++v) e.push_back({root, v, 1000000000});
           record_case(n, root, e);
           compare(n, root, e, chu_liu(n, root, e));
         });
}
