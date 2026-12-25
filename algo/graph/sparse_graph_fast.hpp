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

#ifndef ACM_GRAPH_SPARSE_GRAPH_FAST
#define ACM_GRAPH_SPARSE_GRAPH_FAST
namespace fast
{
// 区间向区间连边：用代表一整段的辅助点，代替逐点连边。
struct SparseGraph
{
  // g 的 1 到 n 号点是原来的点，后面都是辅助点。
  WeightedGraph g;
  // 长 2^k 的段叫第 k 层，base[k] 是这层第一个辅助点的编号。
  vector<int> base{0};
  // B 是块长，约为 log n，恰好等于 2^H。
  int B, H;
  // 相邻两段的起点差：不超过 B 的段每个位置都建，更长的隔 B 建。
  int step(int k) const { return k > H ? B : 1; }
  // 第 k 层从 l 开始的段的点号。
  // d 为 0 是出段（段内的点能走到它），为 1 是入段（它能走到段内的点）。
  // 单个点（第 0 层）不分出入，点号就是 l。
  int id(int k, int l, int d) const
  {
    return k ? base[k] + 2 * ((l - 1) >> (k > H ? H : 0)) + d : l;
  }

  explicit SparseGraph(int n)
      : B(bit_floor((u64)bit_width((u64)n | 1))), H(bit_width((u64)B) - 1)
  {
    // z 是下一个可用的点号。先给每层分配编号，再一次开好图。
    int z = n + 1;
    for (int k = 1; (1LL << k) <= n; ++k)
      base.push_back(z), z += 2 * ((n - (1LL << k)) / step(k) + 1);
    g.resize(z);
    // 每段由两个长 h 的半段拼成，用权 0 的边连起来。
    for (int k = 1; k < ssize(base); ++k)
    {
      int h = 1LL << (k - 1);
      for (int l = 1; l + 2 * h - 1 <= n; l += step(k))
      {
        int u = id(k, l, 0);
        // 出段 u：半段连向整段。入段 u+1：整段连向半段。
        for (int i : {l, l + h}) g[id(k - 1, i, 0)].emplace_back(u, 0);
        g[u + 1] = {{id(k - 1, l, 1), 0}, {id(k - 1, l + h, 1), 0}};
      }
    }
  }
  // 从 [l1,r1] 每个点向 [l2,r2] 每个点连一条权 w 的有向边。
  void add(int l1, int r1, int l2, int r2, int w)
  {
    // 选至多四段盖住 [l,r]，段的点号写进 list，返回段数。
    auto cover = [&](int l, int r, int d, int* list)
    {
      int p = 0;
      if (r - l >= B)
      {
        // [x,y] 是中间由整块组成的部分，块从 1、B+1、2B+1 开始。
        // B 是 2 的幂，所以 r & -B 就是把 r 降到 B 的倍数。
        // 两头有零头就各取一个长 B 的段。
        int x = ((l + B - 2) & -B) + 1, y = r & -B;
        if (l < x) list[p++] = id(H, l, d);
        if (y < r) list[p++] = id(H, r - B + 1, d);
        // 这些段已盖满区间就结束，否则还要盖中间的整块。
        if (p * B >= r - l + 1) return p;
        l = x, r = y;
      }
      // 一段从左端起，一段到右端止，长度都是 2^k，可以重叠。
      int k = bit_width((u64)(r - l + 1)) - 1;
      list[p++] = id(k, l, d);
      int i = r + 1 - (1LL << k);
      if (i > l) list[p++] = id(k, i, d);
      return p;
    };
    int out[4], in[4];
    int p = cover(l1, r1, 0, out), q = cover(l2, r2, 1, in);
    // p 段连 q 段：直接连要 p*q 条，经过一个中转点只要 p+q 条。
    if (p * q <= p + q)
    {
      for (int i = 0; i < p; ++i)
        for (int j = 0; j < q; ++j) g[out[i]].emplace_back(in[j], w);
    }
    else
    {
      int u = g.size();
      g.emplace_back().reserve(q);
      for (int i = 0; i < p; ++i) g[out[i]].emplace_back(u, w);
      for (int i = 0; i < q; ++i) g[u].emplace_back(in[i], 0);
    }
  }
};
} // namespace fast
#endif
