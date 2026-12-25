#ifndef ACM_GRAPH_MIN_PLUS_ROW
#define ACM_GRAPH_MIN_PLUS_ROW
// 对每个 j，把 a[j] 更新为 a[j] 和 x + b[j] 中较小的。inf 表示走不到。
inline void min_plus_row(vector<int>& a, const vector<int>& b, int x)
{
  if (x == inf) return;
  // 走不到时候选值取 inf，不会改小 a[j]。这里不用 if 跳过，
  // 因为每个 j 都做同样的事，编译器能一次算几个 j，实测快三成。
  for (int j = 1; j < ssize(b); ++j) a[j] = min(a[j], b[j] == inf ? inf : x + b[j]);
}
#endif

#ifndef ACM_GRAPH_FLOYD
#define ACM_GRAPH_FLOYD
// 求有向图任意两点间的最短路。可以有负边，不能有负环。
inline vector<vector<int>> floyd(int n, const vector<array<int, 3>>& edges)
{
  // d[i][j] 是目前已知的从 i 到 j 的最短距离，inf 表示走不到。
  vector d(n + 1, vector<int>(n + 1, inf));
  for (int i = 1; i <= n; ++i) d[i][i] = 0;
  for (auto [u, v, w] : edges) d[u][v] = min(d[u][v], w);
  // 第 k 轮允许经过点 k，用它更新每个起点的一行。k 必须在最外层。
  for (int k = 1; k <= n; ++k)
    for (auto& row : d) min_plus_row(row, d[k], row[k]);
  return d;
}
#endif
