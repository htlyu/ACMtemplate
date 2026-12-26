#ifndef ACM_DATA_STRUCTURE_PERSISTENT_SEGMENT_TREE
#define ACM_DATA_STRUCTURE_PERSISTENT_SEGMENT_TREE
// 主席树：每次单点修改得到一棵新线段树，旧的还能查。
// Info 是一段的答案，默认是和。换题就自己写结构体和加号。
template <class Info = int> struct PersistentSegmentTree
{
  // l、r 是左右孩子的编号，v 是这一段的答案。
  // 节点很多，编号用 int32_t 存，省内存。
  struct Node
  {
    int32_t l, r;
    Info v;
  };
  int n;
  // 一个版本用它的根的编号表示。0 号是空树，孩子还是 0 号。
  vector<Node> t{{}};
  // m 是预计的修改次数，提前留好空间。
  PersistentSegmentTree(int n, int m = 0) : n(n)
  {
    t.reserve(m * (bit_width((u64)n) + 1) + 1);
  }

  // 用 a[1] 到 a[n] 建一棵树，返回根。从空树开始就不用调用。
  int build(const vector<Info>& a)
  {
    t.reserve(t.capacity() + 2 * n);
    return build(a, 1, n);
  }
  int build(const vector<Info>& a, int L, int R)
  {
    int p = t.size(), m = (L + R) / 2;
    t.push_back({0, 0, a[L]});
    if (L == R) return p;
    int x = build(a, L, m), y = build(a, m + 1, R);
    t[p].l = x, t[p].r = y, t[p].v = t[x].v + t[y].v;
    return p;
  }

  // 在版本 p 的第 i 项上加 x，cover 为 true 就改成 x。返回新版本。
  int update(int p, int i, Info x, bool cover = false)
  {
    int root = t.size(), L = 1, R = n;
    // 从根走到第 i 项，把路过的节点各抄一份，其余的和旧版本共用。
    // 增量可直接加。覆盖时只复制路径，避免对旧段做一次非法拼接。
    while (true)
    {
      t.push_back(t[p]);
      Node& o = t.back();
      if (!cover) o.v = o.v + x;
      if (L == R) break;
      // 下一个新节点的编号是 q。先记下旧孩子，再把孩子换成 q。
      int m = (L + R) / 2, q = t.size();
      if (i <= m) p = o.l, o.l = q, R = m;
      else p = o.r, o.r = q, L = m + 1;
    }
    if (!cover) return root;
    // 改成 x 时，先改叶子，再倒着扫，从下往上用两个孩子重算。
    t.back().v = x;
    for (int q = ssize(t) - 2; q >= root; --q) t[q].v = t[t[q].l].v + t[t[q].r].v;
    return root;
  }

  // 版本 p 的第 l 到 r 项的答案，l > r 时是空的。
  Info query(int p, int l, int r) const { return l > r ? Info() : query(p, 1, n, l, r); }
  Info query(int p, int L, int R, int l, int r) const
  {
    if (!p || (l <= L && R <= r)) return t[p].v;
    int m = (L + R) / 2;
    if (r <= m) return query(t[p].l, L, m, l, r);
    if (m < l) return query(t[p].r, m + 1, R, l, r);
    return query(t[p].l, L, m, l, r) + query(t[p].r, m + 1, R, l, r);
  }

  // 第 i 项存数值 i 的个数。求版本 v 比版本 u 多出的数里第 k 小的。
  int kth(int u, int v, int k) const
  {
    int L = 1, R = n;
    while (L < R)
    {
      // c 是多出的数里落在左半边的个数。
      int m = (L + R) / 2, c = t[t[v].l].v - t[t[u].l].v;
      if (k <= c) u = t[u].l, v = t[v].l, R = m;
      else k -= c, u = t[u].r, v = t[v].r, L = m + 1;
    }
    return L;
  }
};
#endif
