#ifndef ACM_GRAPH_WEIGHTED_ARC
#define ACM_GRAPH_WEIGHTED_ARC
// 一条出边：终点、边权、原边编号（不需要就不填）。
struct WeightedArc
{
  int to, weight, id = 0;
};
// g[u] 存从 u 出发的所有边。
using WeightedGraph = vector<vector<WeightedArc>>;
#endif

#ifndef ACM_GRAPH_DIJKSTRA
#define ACM_GRAPH_DIJKSTRA
// 最短距离、路上的前一个点、进来的那条边的编号、确定的先后。
struct ShortestPaths
{
  vector<int> dist, parent, edge, order;
};

// 从 s 出发求最短路和路线，边权不能为负。
inline ShortestPaths dijkstra(const WeightedGraph& g, int s)
{
  int n = ssize(g) - 1;
  ShortestPaths p{vector<int>(n + 1, inf), vector<int>(n + 1), vector<int>(n + 1), {}};
  // 图里一个点都没有，直接返回。
  if (n <= 0) return p;
  // last[v] 是走到 v 的最后一条边的边权，done[v] 表示 v 已经确定。
  vector<int> last(n + 1);
  vector<char> done(n + 1);
  // 小根堆，存（距离，最后一条边的边权，点号）。
  // 距离相同时，最后一条边短的先出堆。
  using Node = array<int, 3>;
  priority_queue<Node, vector<Node>, greater<>> q;
  p.dist[s] = 0;
  q.push({0, 0, s});
  while (!q.empty())
  {
    int x = q.top()[0], u = q.top()[2];
    q.pop();
    // 确定过的点再次出堆，是旧记录，扔掉。
    if (done[u]) continue;
    done[u] = 1;
    p.order.push_back(u);
    for (auto [v, w, id] : g[u])
    {
      // 换题改这里：t 是经过 u 到 v 的距离。
      int t = x + w;
      // 更近就更新。一样近时，最后一条边更短也更新。
      // 已确定的点不能再改，否则 0 权边会让 parent 绕成圈。
      if (t < p.dist[v] || (t == p.dist[v] && !done[v] && w < last[v]))
      {
        p.dist[v] = t;
        p.parent[v] = u;
        p.edge[v] = id;
        last[v] = w;
        q.push({t, w, v});
      }
    }
  }
  return p;
}
#endif
