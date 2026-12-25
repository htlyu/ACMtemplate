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

#ifndef ACM_GRAPH_SPFA
#define ACM_GRAPH_SPFA
// 从邻接表求最短路，可以有负边。走得到负环时返回 nullopt。
optional<vector<int>> spfa(const WeightedGraph& g, int s)
{
  int n = ssize(g) - 1;
  // cnt[v] 是当前到 v 的最短路用了几条边，inq[v] 表示 v 在不在队里。
  // fa[v] 是最近一次让 v 变近的点，起点还没被更新时为 0。
  vector<int> d(n + 1, inf), cnt(n + 1), fa(n + 1);
  vector<char> inq(n + 1);
  queue<int> q;
  // s 为 0 时所有点都是起点，否则只有 s 一个起点。
  for (int i = 1; i <= n; i++)
    if (s == 0 || i == s)
    {
      d[i] = 0;
      q.push(i);
      inq[i] = 1;
    }
  while (!q.empty())
  {
    int u = q.front();
    q.pop();
    inq[u] = 0;
    // fa[u] 又在队里，说明它又变近了，等会儿一定会再更新 u，
    // 现在处理 u 是白费力气。删掉这行也对，只是会变慢。
    if (inq[fa[u]]) continue;
    for (auto [v, w, id] : g[u])
      // 换题改这里：松弛条件和新的距离。
      if (d[u] + w < d[v])
      {
        d[v] = d[u] + w;
        cnt[v] = cnt[u] + 1;
        fa[v] = u;
        // 只有 n 个点，路上却有 n 条边，必有点重复，也就是有负环。
        if (cnt[v] >= n) return nullopt;
        if (!inq[v]) q.push(v);
        inq[v] = 1;
      }
  }
  return d;
}
#endif
