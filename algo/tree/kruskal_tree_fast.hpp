#ifndef ACM_TREE_KRUSKAL_TREE_FAST
#define ACM_TREE_KRUSKAL_TREE_FAST
namespace fast
{
// Kruskal 重构树：把合并过程记成一棵树，查询瓶颈和连通块。
// 瓶颈指两点间各条路上的最大权值，最小能是多少。
struct KruskalTree
{
  // 重构树本身，边合并边做重链剖分。
  struct Tree
  {
    // parent 是父亲，子树占编号 in 到 out，rev 由编号查点。
    // top 是所在重链（一路走最大子树的孩子）的最上端。
    // 建树期间借用：in 是子树大小，top 是重儿子，out 是轻儿子的排位。
    int n, root;
    vector<int> parent, in, out, rev, top;
    explicit Tree(int m) : parent(m), in(m, 1), out(m), rev(m), top(m) { in[0] = 0; }
    // 建树时 rev 兼作并查集。0 表示这个点还没加入。
    // 负数表示它是代表，相反数是这一块在重构树里的根。正数是上级。
    int find(int u) { return rev[u] < 0 ? u : rev[u] = find(rev[u]); }
    // 把 x 挂到 p 下面，并让子树最大的孩子留在 top[p]。
    void link(int p, int x)
    {
      if (x == p) return;
      parent[x] = p;
      in[p] += in[x];
      if (in[x] > in[top[p]]) swap(x, top[p]);
      // x 现在是轻儿子，记下到它为止所有轻儿子的总大小。
      out[x] = in[p] - 1 - in[top[p]];
    }
    // 合并 u 和 v 所在的块，两块的重构根都挂到 p 下。
    bool join(int u, int v, int p)
    {
      u = find(u), v = find(v);
      if (u == v) return false;
      // a 和 b 是两块在重构树里的根。
      int a = -rev[u], b = -rev[v];
      // 并查集按大小合并，与重构树谁当父亲无关。
      if (in[a] < in[b]) swap(u, v);
      link(p, a);
      link(p, b);
      rev[u] = -p;
      rev[v] = u;
      return true;
    }
    // 加一个总根 r，把各块接起来，再给所有点分配最终编号。
    void finish(int r, const vector<int>& order = {})
    {
      n = root = r;
      for (int i = 1; i < r; ++i)
        if (rev[i] < 0) link(r, -rev[i]);
      in[r] = 1;
      out[r] = top[r] = rev[1] = r;
      // 从后合并的往前走，父亲总比孩子先处理。
      // 重儿子紧跟父亲，轻儿子按排位从父亲那段的右端往左放。
      for (int i = r - 1; i; --i)
      {
        int u = order.empty() ? i : order[i - 1], p = parent[u], s = in[u];
        top[u] = out[u] ? u : top[p];
        in[u] = out[u] ? out[p] - out[u] + 1 : in[p] + 1;
        out[u] = in[u] + s - 1;
        rev[in[u]] = u;
      }
      // 开头按最多的点数开，把没用到的尾巴去掉。
      for (auto a : {&parent, &in, &out, &rev, &top}) a->resize(r + 1);
    }
    bool is_ancestor(int u, int v) const { return in[u] <= in[v] && in[v] <= out[u]; }
    // 从 u 往上找最高的满足 ok 的点。先整链跳，再在链上二分。
    int highest_ancestor(int u, auto ok) const
    {
      if (!ok(u)) return 0;
      while (parent[top[u]] && ok(parent[top[u]])) u = parent[top[u]];
      return *partition_point(rev.begin() + in[top[u]], rev.begin() + in[u],
                              [&](int x) { return !ok(x); });
    }
    int lca(int u, int v) const
    {
      while (top[u] != top[v])
      {
        if (in[u] < in[v]) swap(u, v);
        u = parent[top[u]];
      }
      return in[u] < in[v] ? u : v;
    }
  };
  // n 是原图点数，vertex 表示用点权建树。
  int n;
  bool descending, vertex;
  // weight 是重构树各点的权值，边权版中原图的点记 0。
  vector<int> weight;
  Tree h;
  // 降序时取相反数，大小关系就反过来。
  int key(int x) const { return descending ? -x : x; }
  // 边权版：按边权排序，每次真正合并都新建一个点 r 来记录。
  KruskalTree(int n, vector<array<int, 3>> edges, bool desc = false)
      : n(n), descending(desc), vertex(false), weight(n + min<int>(n, ssize(edges)) + 2),
        h(weight.size())
  {
    int r = n + 1;
    ranges::sort(edges, {}, [&](auto e) { return key(e[2]); });
    for (int u = 1; u <= n; ++u) h.rev[u] = -u;
    for (auto [u, v, w] : edges)
      if (h.join(u, v, r)) weight[r++] = w;
    h.finish(r);
    weight.resize(r + 1);
  }
  // 点权版：按点权逐个加入点，新点直接当合并后的根。
  KruskalTree(const vector<vector<int>>& g, const vector<int>& values, bool desc = false)
      : n(max<int>(0, ssize(values) - 1)), descending(desc), vertex(true), weight(n + 2),
        h(n + 2)
  {
    // 先借 weight 存加入顺序，最后再换成点权。
    span order(weight.data(), n);
    iota(order.begin(), order.end(), 1LL);
    if (n && !is_sorted(values.begin() + 1, values.end()))
      ranges::sort(order, {}, [&](int u) { return values[u]; });
    if (desc) reverse(order.begin(), order.end());
    for (int u : order)
    {
      h.rev[u] = -u;
      // 只与已加入的邻居合并。
      for (int v : g[u])
        if (h.rev[v]) h.join(u, v, u);
    }
    h.finish(n + 1, weight);
    copy(values.begin(), values.end(), weight.begin());
  }
  int lca(int u, int v) const
  {
    int p = h.lca(u, v);
    return p == h.root ? 0 : p;
  }
  // 从 u 出发只走满足阈值的边或点，返回所在连通块的重构根。
  int component(int u, int limit, bool strict = false) const
  {
    auto ok = [&](int x)
    {
      // 总根是为连成一棵树额外加的，不能走到。
      if (x == h.root) return false;
      // 边权版中原图的点没有权值，总能停留。
      if (!vertex && x <= n) return true;
      if (weight[x] == limit) return !strict;
      return key(weight[x]) < key(limit);
    };
    return h.highest_ancestor(u, ok);
  }
};
} // namespace fast
#endif
