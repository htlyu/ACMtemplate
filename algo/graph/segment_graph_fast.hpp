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

#ifndef ACM_GRAPH_SEGMENT_GRAPH_FAST
#define ACM_GRAPH_SEGMENT_GRAPH_FAST
namespace fast
{
// 把区间 l..r 拆成若干个线段树节点，对每个节点调用 visit。
inline void segment_nodes(int n, int l, int r, auto visit)
{
  // 整个区间直接用根节点。
  if (n && l == 1 && r == n)
  {
    visit(1);
    return;
  }
  for (l += n - 1, r += n; l < r; l /= 2, r /= 2)
  {
    if (l & 1) visit(l), ++l;
    if (r & 1) --r, visit(r);
  }
}
// 线段树优化建图：给一整段点连边，不必一条条连。
struct SegmentGraph
{
  int n;
  WeightedGraph g;
  // 把线段树节点 i 换成图上的点号。叶子就是原来的点 1..n。
  // 上行树的内部节点用 n+1..2n-1，下行树用 2n..3n-2。
  int up(int i) const { return i < n ? n + i : i - n + 1; }
  int down(int i) const { return i < n ? 2 * n - 1 + i : i - n + 1; }

  explicit SegmentGraph(int n) : n(n), g(max(1LL, 3 * n - 1))
  {
    // 上行树孩子连父亲，下行树父亲连孩子，边权都是 0。
    for (int i = 1; i < n; ++i)
    {
      g[down(i)] = {{down(2 * i), 0}, {down(2 * i + 1), 0}};
      for (int j : {2 * i, 2 * i + 1}) g[up(j)].emplace_back(up(i), 0);
    }
  }
  // 区间里每个点都连向 v。
  void from_range(int l, int r, int v, int w)
  {
    segment_nodes(n, l, r, [&](int i) { g[up(i)].emplace_back(v, w); });
  }
  // u 连向区间里每个点。
  void to_range(int u, int l, int r, int w)
  {
    segment_nodes(n, l, r, [&](int i) { g[u].emplace_back(down(i), w); });
  }
  // l1..r1 的每个点都连向 l2..r2 的每个点。
  void add(int l1, int r1, int l2, int r2, int w)
  {
    if (l1 > r1 || l2 > r2) return;
    // 区间恰好是一个节点就返回节点号，否则返回 0。
    // 条件：长度 d 是 2 的幂，且首个叶子编号 x 是 d 的倍数。
    auto one = [&](int l, int r)
    {
      if (l == 1 && r == n) return 1LL;
      int x = l + n - 1, d = r - l + 1;
      return has_single_bit((u64)d) && !(x & (d - 1)) ? x / d : 0LL;
    };
    if (int i = one(l1, r1)) return to_range(up(i), l2, r2, w);
    if (int i = one(l2, r2)) return from_range(l1, r1, down(i), w);
    // 两边都要拆成多块时，新建中转点 v，避免块与块两两连边。
    int v = g.size();
    // 只为预留空间：算出 l2..r2 会拆成几块。在 mid 处切开后，
    // 左右两段长度的二进制里各有几个 1，就各有几块。
    int x = l2 + n - 1, y = r2 + n;
    u64 h = bit_floor((u64)(x ^ (y - 1)));
    int mid = (y - 1) & -h;
    g.emplace_back().reserve(popcount((u64)(mid - x)) + popcount((u64)(y - mid)));
    from_range(l1, r1, v, w);
    to_range(v, l2, r2, 0);
  }
};
} // namespace fast
#endif
