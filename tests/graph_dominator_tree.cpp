#include "tests/test.hpp"
#include "algo/graph/dominator_tree.hpp"

namespace
{
using Graph = vector<vector<int>>;

// 从 s 出发不经过 ban，标记能走到的点。
vector<char> reach(const Graph& g, int s, int ban)
{
  vector<char> vis(g.size());
  if (s == ban) return vis;
  vector<int> q{s};
  vis[s] = 1;
  for (int i = 0; i < ssize(q); ++i)
    for (int v : g[q[i]])
      if (v != ban && !vis[v]) vis[v] = 1, q.push_back(v);
  return vis;
}

void compare(const Graph& g, int root)
{
  int n = ssize(g) - 1;
  DominatorTree t(g, root);
  auto all = reach(g, root, 0);
  // 删掉 u 后 v 走不到，说明 u 支配 v。cnt[v] 是支配 v 的点数。
  vector<vector<char>> without(n + 1);
  vector<int> cnt(n + 1), at(n + 1);
  for (int u = 1; u <= n; ++u)
  {
    without[u] = reach(g, root, u);
    for (int v = 1; v <= n; ++v) cnt[v] += all[v] && !without[u][v];
  }
  CHECK(ssize(t.idom) == n + 1 && t.order[0] == 0 && t.order[1] == root);
  CHECK(ssize(t.order) == 1 + count(all.begin(), all.end(), 1));
  for (int i = 1; i < ssize(t.order); ++i)
  {
    CHECK(all[t.order[i]] && !at[t.order[i]]);
    at[t.order[i]] = i;
  }
  for (int v = 1; v <= n; ++v)
  {
    int u = t.idom[v];
    if (v == root || !all[v])
    {
      CHECK(u == 0);
      continue;
    }
    // 支配 v 的点排成一条链，最近的那个恰好少被一个点支配。
    CHECK(u != v && all[u] && !without[u][v] && cnt[u] == cnt[v] - 1);
    CHECK(at[u] < at[v]);
  }
}
} // namespace

void test()
{
  compare({{}, {}}, 1);
  compare({{}, {1, 1}}, 1);
  compare({{}, {}, {1}}, 1);
  compare({{}, {2, 3}, {4}, {4}, {5}, {}}, 1);
  {
    // 长链加跳边：偶数点都能被跳过，父亲只能是前面的奇数点。
    int n = 200001;
    Graph g(n + 1);
    for (int i = 1; i < n; ++i) g[i].push_back(i + 1);
    for (int i = 1; i + 2 <= n; i += 2) g[i].push_back(i + 2);
    DominatorTree t(g, 1);
    for (int v = 2; v <= n; ++v) CHECK(t.idom[v] == (v % 2 ? v - 2 : v - 1));
  }
  {
    // 前一半是长链，后一半都挂在链尾，又都有从 1 直达的边。
    // 逐个往上找父亲会变成平方级，这里检查跳跃是否有效。
    int n = 200000, h = n / 2;
    Graph g(n + 1);
    for (int i = 1; i < h; ++i) g[i].push_back(i + 1);
    for (int i = h + 1; i <= n; ++i) g[h].push_back(i), g[1].push_back(i);
    DominatorTree t(g, 1);
    for (int v = 2; v <= n; ++v) CHECK(t.idom[v] == (v <= h ? v - 1 : 1));
    CHECK(t.idom[1] == 0);
  }
  stress("graph_dominator_tree",
         [](mt19937_64& rng)
         {
           int n = rnd(rng, 1, 25), root = rnd(rng, 1, n), kind = rnd(rng, 0, 2);
           Graph g(n + 1);
           // 1 类先放一条随机长链，2 类先放一棵随机树，让大多数点走得到。
           vector<int> p(n);
           iota(p.begin(), p.end(), 1LL);
           swap(p[0], p[root - 1]);
           shuffle(p.begin() + 1, p.end(), rng);
           if (kind)
             for (int i = 1; i < n; ++i)
               g[p[kind == 1 ? i - 1 : rnd(rng, 0, i - 1)]].push_back(p[i]);
           for (int m = rnd(rng, 0, kind ? n : 3 * n); m--;)
             g[rnd(rng, 1, n)].push_back(rnd(rng, 1, n));
           record_case(root, g);
           compare(g, root);
         });
}
