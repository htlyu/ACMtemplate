#ifndef ACM_GRAPH_DENSE_DIJKSTRA
#define ACM_GRAPH_DENSE_DIJKSTRA
// 用邻接矩阵求 s 到每个点的最短距离，g[u][v] 是 u 到 v 的边权。
inline vector<int> dense_dijkstra(const vector<vector<int>>& g, int s)
{
  int n = ssize(g) - 1;
  vector<int> d(n + 1, inf);
  if (n <= 0) return d;
  // done[v] 为 1 表示 v 的最短距离已经确定。
  vector<char> done(n + 1);
  d[s] = 0;
  // u 是这一轮要确定的点，第一轮就是起点。
  int u = s;
  while (u)
  {
    done[u] = 1;
    // 用 u 更新还没确定的点，同时选出其中最近的，下一轮确定它。
    // d[0] 一直是 inf，没有能走到的点时 next 仍为 0，循环结束。
    int next = 0;
    for (int v = 1; v <= n; ++v)
      if (!done[v])
      {
        d[v] = min(d[v], d[u] + g[u][v]);
        if (d[v] < d[next]) next = v;
      }
    u = next;
  }
  return d;
}
#endif
