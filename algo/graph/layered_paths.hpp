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

#ifndef ACM_GRAPH_LAYERED_PATHS
#define ACM_GRAPH_LAYERED_PATHS
// 最多 k 条边免费，求 s 到每个点的最小费用。
vector<int> free_edge_paths(const WeightedGraph& g, int s, int k)
{
  // 算到第 j 层时，d[v] 是最多用 j 张免费券走到 v 的最小费用。
  vector<int> d(g.size(), inf);
  if (g.size() <= 1) return d;
  // order 从近到远记下本层变便宜的点，q 是小根堆，都存（费用，点号）。
  using Node = pair<int, int>;
  vector<Node> order;
  priority_queue<Node, vector<Node>, greater<>> q;
  d[s] = 0;
  q.push({0, s});
  for (int j = 0;; ++j)
  {
    // 层内跑普通 Dijkstra，只走付费边。
    order.clear();
    while (!q.empty())
    {
      auto [x, u] = q.top();
      q.pop();
      // 费用对不上，是旧记录，扔掉。
      if (x != d[u]) continue;
      order.push_back({x, u});
      for (auto [v, w, id] : g[u])
      {
        // 换题改这里：y 是付费走这条边后的费用。
        int y = x + w;
        if (y < d[v])
        {
          d[v] = y;
          q.push({y, v});
        }
      }
    }
    // 券用完了，或者这一层没有点变便宜，结束。
    if (j == k || order.empty()) return d;
    // 用一张券走一条边，进入下一层。x 是 order 里记的旧费用，
    // 所以改 d[v] 不影响后面的点，一层只会用一张券。
    for (auto [x, u] : order)
      for (auto [v, w, id] : g[u])
      {
        // 换题改这里：y 是用券后的费用，半价就写 x + w / 2。
        int y = x;
        if (y < d[v])
        {
          d[v] = y;
          q.push({y, v});
        }
      }
  }
}
#endif
