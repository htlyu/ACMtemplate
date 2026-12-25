#ifndef ACM_GRAPH_MIN_CYCLE_FAST
#define ACM_GRAPH_MIN_CYCLE_FAST
namespace fast
{
// 无向图，边权不为负。返回最小环长度和任意两点的最短距离。
// 环至少要有三个点，自环和两点来回走的不算。
inline pair<int, vector<vector<int>>> min_cycle(int n, const vector<array<int, 3>>& edges)
{
  // 每条边先只存在小号到大号的格子里，重边留最短的。
  vector d(n + 1, vector<int>(n + 1, inf));
  for (auto [u, v, w] : edges)
  {
    if (u > v) swap(u, v);
    d[u][v] = min(d[u][v], w);
  }
  int ans = inf;
  // tag[j] 等于 k，表示有以 j 为一端的路会因经过 k 变短。
  vector<int> tag(n + 1);
  // 逐个加入点 k。此时更小的点之间，最短距离已经算好。
  for (int k = 1; k <= n; ++k)
  {
    // x[j] 是 k 到 j 的最短距离，下面逐个加入 k 的邻居来更新。
    auto& x = d[k];
    x[k] = 0;
    // d[i][k] 还是原边长。x[i] 只经过 i 之前的邻居，
    // 所以它加上这条边一定围成至少三个点的环。
    for (int i = 1; i < k; ++i)
    {
      int w = d[i][k];
      ans = min(ans, w + x[i]);
      // 绕路已经不比这条边长，这条边对最短路没用。
      if (w >= x[i]) continue;
      for (int j = 1; j < k; ++j)
      {
        // h 是加入 k 之前 i 到 j 的距离。经过 k 更短就标记 j。
        int h = d[i][j];
        if (w + x[j] < h) tag[j] = k;
        x[j] = min(x[j], w + h);
      }
    }
    // 写回 k 到各点的距离，再更新经过 k 变短的点对。
    // 这样的点对至少有一端带标记，所以只从带标记的点扫。
    for (int i = 1; i < k; ++i)
    {
      d[i][k] = x[i];
      if (tag[i] != k) continue;
      for (int j = 1; j < k; ++j)
      {
        int t = x[i] + x[j];
        if (t < d[i][j]) d[i][j] = d[j][i] = t;
      }
    }
  }
  return {ans, move(d)};
}
} // namespace fast
#endif
