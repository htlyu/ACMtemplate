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

#ifndef ACM_GRAPH_DISTANCES
#define ACM_GRAPH_DISTANCES
// 求 s 到每个点的最短距离，边权不能为负。
inline vector<int> distances(const WeightedGraph& g, int s)
{
  vector<int> d(g.size(), inf);
  if (g.size() <= 1) return d;
  d[s] = 0;
  // 小根堆，存（距离，点号），最近的在堆顶。
  priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> q;
  q.emplace(0, s);
  while (!q.empty())
  {
    auto [x, u] = q.top();
    q.pop();
    // u 后来找到过更短的路，这份是旧记录，扔掉。
    if (x != d[u]) continue;
    for (auto [v, w, id] : g[u])
      // 换题改这里：经过 u 到 v 更近，就更新并入堆。
      if (x + w < d[v])
      {
        d[v] = x + w;
        q.emplace(d[v], v);
      }
  }
  return d;
}
#endif
