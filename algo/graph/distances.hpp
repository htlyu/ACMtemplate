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
// 也可传一基初始费用 d，inf 表示不是起点。s=0 表示只用 d。
inline vector<int> distances(const WeightedGraph& g, int s, vector<int> d = {})
{
  // 小根堆，存（距离，点号），最近的在堆顶。
  priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> q;
  if (d.empty()) d.assign(g.size(), inf);
  else
    for (int i = 1; i < ssize(g); ++i)
      if (d[i] != inf) q.emplace(d[i], i);
  // 若还指定了零费用起点 s，只在它能改善初值时入堆。
  if (g.size() > 1 && s && d[s] > 0)
  {
    d[s] = 0;
    q.emplace(0, s);
  }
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
