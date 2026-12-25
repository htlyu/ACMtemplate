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

#ifndef ACM_GRAPH_WEIGHTED_GRAPH
#define ACM_GRAPH_WEIGHTED_GRAPH
// 把边表 {u,v,w} 转成邻接表。无向边拆成两条弧，编号相同。
inline WeightedGraph weighted_graph(int n, const vector<array<int, 3>>& edges,
                                    bool undirected = false)
{
  WeightedGraph g(n + 1);
  // 先数每个点有几条出边，一次开够空间，免得边加边扩容。
  vector<int> deg(n + 1);
  for (auto [u, v, w] : edges)
  {
    ++deg[u];
    if (undirected) ++deg[v];
  }
  for (int u = 1; u <= n; ++u) g[u].reserve(deg[u]);
  // 按输入顺序加边，编号从 1 开始。
  int id = 0;
  for (auto [u, v, w] : edges)
  {
    g[u].emplace_back(v, w, ++id);
    if (undirected) g[v].emplace_back(u, w, id);
  }
  return g;
}
#endif
