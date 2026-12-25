#include "tests/test.hpp"
#include "algo/tree/long_chain.hpp"

using Tree = vector<vector<int>>;

// 打乱编号的随机树。kind 决定形状：随机、链、菊花、较深、毛毛虫。
Tree random_tree(mt19937_64& rng, int n, int kind)
{
  vector<int> id(n + 1);
  iota(id.begin(), id.end(), 0);
  shuffle(id.begin() + 1, id.end(), rng);
  Tree g(n + 1);
  for (int i = 2; i <= n; ++i)
  {
    int p = rnd(rng, 1, i - 1);
    if (kind == 1) p = i - 1;
    if (kind == 2) p = 1;
    if (kind == 3) p = max(1LL, i - rnd(rng, 1, 3));
    if (kind == 4) p = i <= n / 2 ? i - 1 : rnd(rng, 1, max(1LL, n / 2));
    g[id[p]].push_back(id[i]);
    g[id[i]].push_back(id[p]);
  }
  for (auto& a : g) shuffle(a.begin(), a.end(), rng);
  return g;
}

void check_tree(const Tree& g, int root)
{
  int n = ssize(g) - 1;
  // 暴力：递归求每个点到根的路径，再逐个祖先累加层数。
  vector<vector<int>> path(n + 1), cnt(n + 1, vector<int>(n + 1));
  auto dfs = [&](auto self, int u, int p) -> void
  {
    path[u] = path[p];
    path[u].push_back(u);
    int m = ssize(path[u]);
    for (int k = 0; k < m; ++k) ++cnt[path[u][m - 1 - k]][k];
    for (int v : g[u])
      if (v != p) self(self, v, u);
  };
  dfs(dfs, root, 0);

  LongChain h(g, root);
  auto best = long_chain_widest(g, h);
  // 不建跳跃表也能做 dp，之后再建也行。
  LongChain lite(g, root, false);
  CHECK(lite.jump.empty() && long_chain_widest(g, lite) == best);
  lite.build_jump();
  CHECK(lite.jump == h.jump);
  CHECK(ssize(h.order) == n && ssize(best) == n + 1);
  for (int u = 1; u <= n; ++u)
  {
    int m = ssize(path[u]);
    CHECK(h.depth[u] == m - 1);
    CHECK(h.parent[u] == (m > 1 ? path[u][m - 2] : 0));
    for (int k = 0; k <= n + 2; ++k)
      CHECK(h.kth_ancestor(u, k) == (k < m ? path[u][m - 1 - k] : 0));
    int len = 0;
    while (len < n && cnt[u][len]) ++len;
    CHECK(h.len[u] == len);
    CHECK((h.son[u] == 0) == (len == 1));
    if (h.son[u]) CHECK(h.parent[h.son[u]] == u && h.len[h.son[u]] == len - 1);
    CHECK(best[u] == max_element(cnt[u].begin(), cnt[u].end()) - cnt[u].begin());
  }
}

void test()
{
  check_tree({{}, {}}, 1);
  check_tree({{}, {2}, {1}}, 1);
  check_tree({{}, {2}, {1}}, 2);
  // 邻接表只存儿子也可以。
  LongChain h({{}, {2, 3}, {4}, {}, {}});
  CHECK(h.kth_ancestor(4, 2) == 1 && h.kth_ancestor(4, 3) == 0 &&
        h.kth_ancestor(3, 1) == 1);

  // 很深的链不能爆栈。
  int n = 200000;
  Tree g(n + 1);
  for (int i = 2; i <= n; ++i)
  {
    g[i - 1].push_back(i);
    g[i].push_back(i - 1);
  }
  LongChain deep(g, n);
  for (int k = 0; k < n; k += 997) CHECK(deep.kth_ancestor(1, k) == k + 1);
  CHECK(deep.kth_ancestor(1, n - 1) == n && deep.kth_ancestor(1, n) == 0);
  CHECK(long_chain_widest(g, deep)[n] == 0);

  // 大一点的树，跳跃表有多层。答案和一步步往上走比，层数和逐个祖先累加比。
  mt19937_64 rng(1);
  for (int kind = 0; kind < 5; ++kind)
  {
    int m = 2000, root = rnd(rng, 1, m);
    Tree t = random_tree(rng, m, kind);
    LongChain big(t, root);
    auto best = long_chain_widest(t, big);
    vector<vector<int>> cnt(m + 1, vector<int>(m + 1));
    for (int u = 1; u <= m; ++u)
    {
      int k = 0;
      for (int v = u; v; v = big.parent[v], ++k)
      {
        CHECK(big.kth_ancestor(u, k) == v);
        ++cnt[v][k];
      }
      CHECK(big.kth_ancestor(u, k) == 0);
    }
    for (int u = 1; u <= m; ++u)
      CHECK(best[u] == max_element(cnt[u].begin(), cnt[u].end()) - cnt[u].begin());
  }

  stress("tree_long_chain",
         [](mt19937_64& rng)
         {
           int n = rnd(rng, 1, 40);
           Tree g = random_tree(rng, n, rnd(rng, 0, 4));
           int root = rnd(rng, 1, n);
           record_case(n, root, g);
           check_tree(g, root);
         });
}
