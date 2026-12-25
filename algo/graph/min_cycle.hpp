#ifndef ACM_GRAPH_MIN_CYCLE
#define ACM_GRAPH_MIN_CYCLE
// 无向图，边权不为负。返回最小环长度和任意两点的最短距离。
// 环至少要有三个点，自环和两点来回走的不算。
inline pair<int, vector<vector<int>>> min_cycle(int n, const vector<array<int, 3>>& edges)
{
  // g 存原来的边长，一直不变。重边留最短的，inf 表示没有边。
  vector g(n + 1, vector<int>(n + 1, inf));
  for (auto [u, v, w] : edges) g[u][v] = g[v][u] = min(g[u][v], w);
  // d 存目前的最短距离。两个方向一样长，只更新 i > j 的一半，最后抄过去。
  auto d = g;
  for (int i = 1; i <= n; ++i) d[i][i] = 0;
  int ans = inf;
  vector<int> x(n + 1);
  for (int k = 1; k <= n; ++k)
  {
    // 先算环：k 走一条边到 i，走最短路到 j，再走一条边回 k。
    // 这时 d 只经过比 k 小的点，所以中间那段不会碰到 k。
    // 换题改这里：环的长度怎么算。
    for (int i = 1; i < k; ++i)
      if (g[k][i] != inf)
        for (int j = 1; j < i; ++j) ans = min(ans, g[k][i] + d[i][j] + g[k][j]);
    // 再做普通的 Floyd，允许经过 k。换题改这里：路的长度怎么算。
    // x[i] 是 k 到 i 的距离，查 d 时大号在前，因为只更新了那一半。
    for (int i = 1; i <= n; ++i) x[i] = d[max(i, k)][min(i, k)];
    for (int i = 1; i <= n; ++i)
      if (x[i] != inf)
        for (int j = 1; j < i; ++j) d[i][j] = min(d[i][j], x[i] + x[j]);
  }
  for (int i = 1; i <= n; ++i)
    for (int j = 1; j < i; ++j) d[j][i] = d[i][j];
  return {ans, move(d)};
}
#endif
