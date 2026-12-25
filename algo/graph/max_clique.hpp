#ifndef ACM_GRAPH_MAX_CLIQUE
#define ACM_GRAPH_MAX_CLIQUE
// 最大团：选尽量多的点，两两之间都有边。返回选中的点，顺序不定。
// independent 填 true 就改求最大独立集：两两之间都没有边。
inline vector<int> max_clique(int n, const vector<array<int, 2>>& edges,
                              bool independent = false)
{
  // g[u][v] 为 1 表示 u 和 v 可以同时选。
  vector g(n + 1, vector<char>(n + 1, independent));
  for (auto [u, v] : edges) g[u][v] = g[v][u] = !independent;
  vector<int> deg(n + 1, inf), id(n), best, cur;
  for (int u = 1; u <= n; ++u)
  {
    g[u][u] = 1;
    deg[u] = accumulate(g[u].begin() + 1, g[u].end(), 0LL);
  }
  // 给点重新编号 0 到 n-1，id[i] 是原来的点号。
  // 每次删掉度数最小的点，先删的编号大。这样编号大的点邻居少，先枚举它。
  for (int i = n - 1; i >= 0; --i)
  {
    int u = ranges::min_element(deg) - deg.begin();
    id[i] = u;
    deg[u] = inf;
    for (int v = 1; v <= n; ++v) deg[v] -= g[u][v];
  }
  // 点集用二进制位存，64 个点挤进一个数。a[i] 是 i 能搭配的点，含 i 自己。
  using Bits = vector<u64>;
  int m = (n + 63) / 64;
  vector a(n, Bits(m));
  for (int i = 0; i < n; ++i)
    for (int j = 0; j < n; ++j) a[i][j / 64] |= u64(g[id[i]][id[j]]) << (j % 64);

  // cur 是已经选的点。p 是还能选的点，都和 cur 里每个点相连。
  auto dfs = [&](auto&& self, Bits& p) -> void
  {
    if (cur.size() > best.size()) best = cur;
    // 给 p 里的点染色，同色的点两两没有边，所以每种颜色最多选一个。
    // 只用前 need 种颜色的点，最多再选 need 个，超不过 best，不用枚举。
    int need = ssize(best) - ssize(cur);
    // q 存要枚举的点和它的颜色，rest 是还没染色的点。
    vector<array<int, 2>> q;
    Bits rest = p, c;
    for (int k = 1; ranges::any_of(rest, identity{}); ++k)
    {
      // c 是还能染第 k 种颜色的点，每次取编号最小的 v。
      c = rest;
      for (int j = 0; j < m; ++j)
        while (c[j])
        {
          int v = 64 * j + countr_zero(c[j]);
          rest[j] ^= 1ULL << (v % 64);
          // 去掉 v 和它的邻居，前面的组已经空了，从第 j 组开始。
          for (int t = j; t < m; ++t) c[t] &= ~a[v][t];
          if (k > need) q.push_back({v, k});
        }
    }
    // 从颜色编号最大的点枚举。枚举完就从 p 里删掉，以后不再选它。
    for (auto [v, k] : q | views::reverse)
    {
      // 剩下的点只有 k 种颜色，全选上也超不过 best，就停。
      if (ssize(cur) + k <= ssize(best)) break;
      p[v / 64] ^= 1ULL << (v % 64);
      // c 换个用处，省得再开数组：选了 v 以后还能选的点。
      for (int t = 0; t < m; ++t) c[t] = p[t] & a[v][t];
      cur.push_back(v);
      self(self, c);
      cur.pop_back();
    }
  };
  // 一开始所有点都能选。
  Bits all(m);
  for (int i = 0; i < n; ++i) all[i / 64] |= 1ULL << (i % 64);
  dfs(dfs, all);
  for (int& v : best) v = id[v];
  return best;
}
#endif
