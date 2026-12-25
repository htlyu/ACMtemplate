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

#ifndef ACM_GRAPH_SPARSE_GRAPH
#define ACM_GRAPH_SPARSE_GRAPH
// ST 表优化建图：一段点向另一段点连边，不必一条条连。
struct SparseGraph
{
  int n;
  // g 的 1 到 n 号点是原来的点，后面都是辅助点。
  WeightedGraph g;
  // 长 2^k 的段叫第 k 层。返回第 k 层从 l 开始的段的点号。
  // d 为 0 是出段（段内的点能走到它），为 1 是入段（它能走到段内的点）。
  // 第 0 层是单个点，不分出入，点号就是 l。
  int id(int k, int l, int d) const { return k ? (2 * k - d) * n + l : l; }

  explicit SparseGraph(int n) : n(n)
  {
    // K 是最高的层，每层的出段、入段各留 n 个点号。
    int K = bit_width((u64)n) - 1;
    g.resize((2 * K + 1) * n + 1);
    for (int k = 1; k <= K; ++k)
    {
      // 每段由两个长 h 的半段拼成，用权 0 的边连起来。
      int h = 1LL << (k - 1);
      for (int l = 1; l + 2 * h - 1 <= n; ++l)
      {
        int out = id(k, l, 0), in = id(k, l, 1);
        g[out].reserve(2);
        // 出段：半段连向整段。入段：整段连向半段。
        g[id(k - 1, l, 0)].emplace_back(out, 0);
        g[id(k - 1, l + h, 0)].emplace_back(out, 0);
        g[in] = {{id(k - 1, l, 1), 0}, {id(k - 1, l + h, 1), 0}};
      }
    }
  }
  // 从 [l1,r1] 每个点向 [l2,r2] 每个点连一条权 w 的有向边。
  void add(int l1, int r1, int l2, int r2, int w)
  {
    // 两个长 2^k 的段盖住 [l1,r1]，后一段从 x 开始。[l2,r2] 同理。
    int k = bit_width((u64)(r1 - l1 + 1)) - 1, x = r1 + 1 - (1LL << k);
    int j = bit_width((u64)(r2 - l2 + 1)) - 1, y = r2 + 1 - (1LL << j);
    // 换题改这里：出段连到中转点 u，u 再连到入段，权 w 只算一次。
    int u = g.size();
    g.emplace_back().reserve(2);
    g[id(k, l1, 0)].emplace_back(u, w);
    g[u].emplace_back(id(j, l2, 1), 0);
    // x = l1 说明两段是同一段，不重复连。
    if (x > l1) g[id(k, x, 0)].emplace_back(u, w);
    if (y > l2) g[u].emplace_back(id(j, y, 1), 0);
  }
};
#endif
