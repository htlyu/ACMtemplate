#ifndef ACM_GRAPH_SIGNED_PATHS_FAST
#define ACM_GRAPH_SIGNED_PATHS_FAST
namespace fast
{
// 从边表求最短路，可以有负边。走得到负环时返回 nullopt。
optional<vector<int>> bellman_ford(int n, const vector<array<int, 3>>& edges, int s)
{
  // 把边按顺序切成最多 64 块，每块 2 的 k 次方条。
  int m = edges.size(), k = bit_width((u64)((m - 1) / 64));
  // out[u] 的第 b 位为 1，表示第 b 块里有从 u 出发的边。
  vector<u64> out(n + 1);
  for (int i = 0; i < m; i++) out[edges[i][0]] |= 1ULL << (i >> k);
  // s 为 0 时所有点都是起点，距离都从 0 开始。
  int init = s ? inf : 0;
  vector<int> d(n + 1, init);
  d[s] = 0;
  // touched 是距离曾从初值变小的点数，每个点只数一次。
  // 不重复经过点的路，边数不会超过它。
  int touched = 0;
  // len[v] 是最近一次让 v 变近的那条路有几条边。
  vector<int> len(n + 1);
  // live 的第 b 位为 1，表示第 b 块还需要扫。
  u64 live = s ? out[s] : ~0ULL;
  // 正着扫 1 轮，反着扫 2 轮，再正着扫 4 轮，依次加倍。
  for (u64 pass = 1; live; ++pass)
  {
    int step = bit_width(pass) % 2 ? 1 : -1;
    for (int b = step > 0 ? 0 : 63; 0 <= b && b < 64; b += step)
      if (live >> b & 1)
      {
        // 先清标记再扫。途中若又变近，这一块还能重新被标上。
        live ^= 1ULL << b;
        int l = b << k, r = min(m, (b + 1) << k);
        for (int i = step > 0 ? l : r - 1; l <= i && i < r; i += step)
        {
          auto [u, v, w] = edges[i];
          if (d[u] != inf && d[u] + w < d[v])
          {
            touched += d[v] == init;
            d[v] = d[u] + w;
            len[v] = len[u] + 1;
            // 边数过多，说明路上有重复的点，也就是有负环。
            if (len[v] > touched) return nullopt;
            // v 变近了，含有 v 的出边的块都要再扫。
            live |= out[v];
          }
        }
      }
  }
  d[0] = inf;
  return d;
}
} // namespace fast
#endif
