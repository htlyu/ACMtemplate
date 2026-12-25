#ifndef ACM_GRAPH_SIGNED_PATHS
#define ACM_GRAPH_SIGNED_PATHS
// 从边表求最短路，可以有负边。走得到负环时返回 nullopt。
optional<vector<int>> bellman_ford(int n, const vector<array<int, 3>>& edges, int s)
{
  int m = edges.size();
  // s 为 0 时所有点都是起点，距离都从 0 开始。
  // cnt[v] 是当前到 v 的最短路用了几条边。
  vector<int> d(n + 1, s ? inf : 0), cnt(n + 1);
  d[s] = 0;
  // 一轮扫一遍所有边，直到某一轮没有任何点变近。
  bool changed = true;
  for (int round = 1; changed; round++)
  {
    changed = false;
    // 奇数轮正着扫，偶数轮倒着扫，边的顺序不巧时也能少扫几轮。
    int step = round % 2 ? 1 : -1;
    for (int i = step > 0 ? 0 : m - 1; 0 <= i && i < m; i += step)
    {
      auto& [u, v, w] = edges[i];
      // 换题改这里：松弛条件和新的距离。d[u] 为 inf 时 u 还走不到。
      if (d[u] + w < d[v] && d[u] != inf)
      {
        d[v] = d[u] + w;
        cnt[v] = cnt[u] + 1;
        // 只有 n 个点，路上却有 n 条边，必有点重复，也就是有负环。
        if (cnt[v] >= n) return nullopt;
        changed = true;
      }
    }
  }
  d[0] = inf;
  return d;
}
#endif
