#ifndef ACM_TREE_LCA_RMQ
#define ACM_TREE_LCA_RMQ
// 树不变时，常数时间求最近公共祖先 LCA。
struct LcaRmq
{
  // in 是 DFS 序。label 是链的标签，标签相同的点连成一条竖链。
  // mask 的每个 1 对应根到该点途经的一条链。
  // up[i] 是 DFS 序为 i 的点所在链的链顶的父亲。
  // 用 32 位存，省内存也更快。
  vector<unsigned> in, label, mask, up;
  // 取出二进制最低位的 1，例如 6 得到 2。
  static int low(int x) { return x & -x; }

  explicit LcaRmq(const vector<vector<int>>& g = {}, int root = 1)
  {
    int n = ssize(g) - 1;
    if (n <= 0) return;
    in.resize(n + 1);
    mask.resize(n + 1);
    up.resize(n + 1);
    // up 左边存 DFS 序，右边当栈用，两边不会撞上。mask 暂存父亲。
    up[n] = root;
    for (int i = 1, k = n; i <= n; ++i)
    {
      int u = up[k++];
      up[i] = u;
      in[u] = i;
      for (int v : g[u])
        if (v != mask[u])
        {
          mask[v] = u;
          up[--k] = v;
        }
    }
    build();
  }
  // 直接借用树剖算好的 DFS 序和父亲。
  explicit LcaRmq(const auto& h)
      : in(h.in.begin(), h.in.end()), mask(h.parent.begin(), h.parent.end()),
        up(h.rev.begin(), h.rev.end())
  {
    build();
  }
  void build()
  {
    // 倒着走，孩子先于父亲。每个点取子树的 DFS 序中 low 最大的数。
    label = in;
    for (int u : views::reverse(up))
    {
      int p = mask[u];
      if (p && low(label[p]) < low(label[u])) label[p] = label[u];
    }
    // 正着走，父亲先于孩子。mask 和 up 从暂存内容改成最终含义。
    // 与父亲同链就沿用父亲那条链的答案，否则自己就是链顶。
    for (auto& x : up)
    {
      int u = x, p = mask[u];
      mask[u] = mask[p] | low(label[u]);
      x = label[u] == label[p] ? up[in[p]] : p;
    }
  }
  int lca(int u, int v) const
  {
    // d 是两个标签最高的不同位，比它低的位不可信，先去掉。
    // 剩下的公共位里最低的是 h，对应离两点最近的共同链。
    int d = bit_floor<u64>((label[u] ^ label[v]) | 1);
    int h = low(mask[u] & mask[v] & -d);
    // 把 x 提到这条共同链上。k 对应 x 往上走时，进入它之前的那条链。
    // 由 k 拼出那条链的标签。标签也是链上某点的 DFS 序，可直接查 up。
    auto lift = [&](int x)
    {
      int k = bit_floor<u64>(mask[x] & (h - 1));
      return k ? up[(label[x] & -k) | k] : x;
    };
    // 两点已在同一条竖链上，DFS 序较小的更靠上，就是 LCA。
    u = lift(u);
    v = lift(v);
    return in[u] < in[v] ? u : v;
  }
};
#endif

#ifndef ACM_TREE_TREE_DIFFERENCE
#define ACM_TREE_TREE_DIFFERENCE
// 树上差分：给很多条路径各加 w，最后求每个点、每条边被加了多少。
// t 是用同一棵树 g 建好的 LCA。每条路径是 {u, v, w}。
// 返回 {point, edge}，edge[u] 对应 u 与它父亲之间的边。
inline array<vector<int>, 2> tree_path_count(const vector<vector<int>>& g,
                                             const LcaRmq& t,
                                             const vector<array<int, 3>>& paths)
{
  int n = ssize(g) - 1;
  vector<int> point(n + 1), edge(n + 1), order(n + 1);
  // 两端各加 w，向上汇总时一路带到根，在 LCA 处减掉两份。
  // LCA 这个点也在路径上，但它上面的边不在，所以单独记进 point。
  for (auto [u, v, w] : paths)
  {
    int p = t.lca(u, v);
    edge[u] += w;
    edge[v] += w;
    edge[p] -= 2 * w;
    point[p] += w;
  }
  // DFS 序倒着走，孩子先于父亲。邻居里 DFS 序更大的就是孩子。
  for (int u = 1; u <= n; ++u) order[t.in[u]] = u;
  for (int i = n; i > 0; --i)
  {
    int u = order[i];
    for (int v : g[u])
      if (t.in[v] > i) edge[u] += edge[v];
    point[u] += edge[u];
  }
  return {point, edge};
}
#endif
