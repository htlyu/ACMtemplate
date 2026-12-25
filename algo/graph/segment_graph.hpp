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

#ifndef ACM_GRAPH_SEGMENT_GRAPH
#define ACM_GRAPH_SEGMENT_GRAPH
// 线段树优化建图：给一整段点连边，不必一条条连。
struct SegmentGraph
{
  int n;
  WeightedGraph g;
  // 线段树节点 p 在上行树、下行树里的点号。叶子共用原来的点 1..n。
  vector<int> up, down;

  explicit SegmentGraph(int n) : n(n), g(n + 1), up(4 * n), down(4 * n)
  {
    g.reserve(3 * n + 1);
    if (n) build(1, 1, n);
  }
  void build(int p, int L, int R)
  {
    if (L == R)
    {
      up[p] = down[p] = L;
      return;
    }
    int mid = (L + R) / 2, ls = 2 * p, rs = 2 * p + 1;
    build(ls, L, mid);
    build(rs, mid + 1, R);
    // 上行树孩子连父亲，下行树父亲连孩子，边权都是 0。
    up[p] = g.size();
    g.emplace_back();
    g[up[ls]].emplace_back(up[p], 0);
    g[up[rs]].emplace_back(up[p], 0);
    down[p] = g.size();
    g.push_back({{down[ls], 0}, {down[rs], 0}});
  }
  // 把区间 l..r 拆成若干个线段树节点，节点编号放进 s。
  void split(int p, int L, int R, int l, int r, vector<int>& s)
  {
    if (l <= L && R <= r)
    {
      s.push_back(p);
      return;
    }
    int mid = (L + R) / 2;
    if (l <= mid) split(2 * p, L, mid, l, r, s);
    if (r > mid) split(2 * p + 1, mid + 1, R, l, r, s);
  }
  // 返回 l..r 拆出的节点编号，空区间返回空表。预留 40 个位置够百万个点用。
  vector<int> nodes(int l, int r)
  {
    vector<int> s;
    s.reserve(40);
    if (l <= r) split(1, 1, n, l, r, s);
    return s;
  }
  // 换题改这里：下面三个函数决定连哪些边、边权是多少。
  // 区间里每个点都连向 v。
  void from_range(int l, int r, int v, int w)
  {
    for (int p : nodes(l, r)) g[up[p]].emplace_back(v, w);
  }
  // u 连向区间里每个点。
  void to_range(int u, int l, int r, int w)
  {
    for (int p : nodes(l, r)) g[u].emplace_back(down[p], w);
  }
  // l1..r1 的每个点都连向 l2..r2 的每个点。
  void add(int l1, int r1, int l2, int r2, int w)
  {
    auto x = nodes(l1, r1), y = nodes(l2, r2);
    if (x.empty() || y.empty()) return;
    // 有一段恰好是一个节点，块与块直接连，不用中转点。
    if (x.size() == 1 || y.size() == 1)
    {
      for (int i : x)
        for (int j : y) g[up[i]].emplace_back(down[j], w);
      return;
    }
    // 两段都有多块时新建中转点 v，避免块与块两两连边。
    int v = g.size();
    g.emplace_back().reserve(y.size());
    for (int i : x) g[up[i]].emplace_back(v, w);
    for (int j : y) g[v].emplace_back(down[j], 0);
  }
};
#endif
