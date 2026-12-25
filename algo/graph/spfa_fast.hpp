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

#ifndef ACM_GRAPH_SPFA_FAST
#define ACM_GRAPH_SPFA_FAST
namespace fast
{
// 从邻接表求最短路，可以有负边。走得到负环时返回 nullopt。
optional<vector<int>> spfa(const WeightedGraph& g, int s)
{
  int n = ssize(g) - 1;
  vector<int> d(n + 1, inf);
  // 有多少个点的距离曾从初值变小，每个点只数一次。
  int touched = 0;
  // p[v] 为 0 表示 v 不在队里，否则是最近一次改善 v 的点。
  // 起点没有这样的点，就记它自己。
  vector<int> p(n + 1);
  queue<int> q;
  // s 为 0 时所有点都是起点，否则只有 s 一个起点。
  for (int i = 1; i <= n; i++)
    if (s == 0 || i == s)
    {
      d[i] = 0;
      p[i] = i;
      q.push(i);
    }
  // 一轮只处理轮开始时已在队里的点。第 pass 轮的点，
  // 对应的路至少有 pass 条边。边数超过 touched 就必有重复点。
  for (int pass = 0; !q.empty(); ++pass)
  {
    if (pass > touched) return nullopt;
    for (int k = q.size(); k; --k)
    {
      int u = q.front();
      q.pop();
      // a 是最近改善 u 的点。a 又在队里，说明 a 又变近了，
      // u 之后一定还会再变近，现在处理它是白费力气。
      int a = p[u];
      p[u] = 0;
      if (p[a]) continue;
      for (auto [v, w, id] : g[u])
        if (d[u] + w < d[v])
        {
          touched += d[v] == (s ? inf : 0);
          d[v] = d[u] + w;
          // 负自环、两点来回变短，都是负环，不必等到轮数超限。
          if (v == u || v == a) return nullopt;
          // 已经在队里就不重复入队，但前一个点仍要改成 u。
          if (!p[v]) q.push(v);
          p[v] = u;
        }
    }
  }
  return d;
}
} // namespace fast
#endif
