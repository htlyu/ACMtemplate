#ifndef ACM_DATA_STRUCTURE_RANGE_ADD_TREE
#define ACM_DATA_STRUCTURE_RANGE_ADD_TREE
// 懒标记线段树：区间加、单点赋值，查区间和、最大值，树上二分。
struct RangeAddTree
{
  // 一段的和、最大值。add 是整段已加、但还没告诉孩子的数。
  struct Node
  {
    int sum = 0, mx = -inf, add = 0;
  };
  int n;
  // 节点 p 的孩子是 2p 和 2p + 1，根是 1。
  vector<Node> tr;

  // 换题改这里：左右两段的答案怎么拼成一段。
  static Node merge(const Node& a, const Node& b)
  {
    // 只问最大值时，前缀数组的段和允许只保留低 64 位。
    return {(int)((u64)a.sum + b.sum), max(a.mx, b.mx), 0};
  }
  // 换题改这里：长度为 len 的一段，每项都加 v，答案和标记怎么变。
  void apply(int p, int len, int v)
  {
    tr[p].sum += (u64)v * len;
    tr[p].mx += v;
    tr[p].add += v;
  }
  void pull(int p) { tr[p] = merge(tr[2 * p], tr[2 * p + 1]); }
  // 往孩子走之前，先把欠着的标记交给两个孩子。
  void push(int p, int L, int R)
  {
    if (!tr[p].add) return;
    int m = (L + R) / 2;
    apply(2 * p, m - L + 1, tr[p].add);
    apply(2 * p + 1, R - m, tr[p].add);
    tr[p].add = 0;
  }

  // 下面的递归函数里，节点 p 管 [L,R]，要处理的是 [l,r]。
  void build(int p, int L, int R, const vector<int>& a)
  {
    if (L == R)
    {
      tr[p] = {a[L], a[L], 0};
      return;
    }
    int m = (L + R) / 2;
    build(2 * p, L, m, a);
    build(2 * p + 1, m + 1, R, a);
    pull(p);
  }
  void add(int p, int L, int R, int l, int r, int v)
  {
    if (l <= L && R <= r) return apply(p, R - L + 1, v);
    push(p, L, R);
    int m = (L + R) / 2;
    if (l <= m) add(2 * p, L, m, l, r, v);
    if (m < r) add(2 * p + 1, m + 1, R, l, r, v);
    pull(p);
  }
  void set(int p, int L, int R, int i, int v)
  {
    if (L == R)
    {
      tr[p] = {v, v, 0};
      return;
    }
    push(p, L, R);
    int m = (L + R) / 2;
    if (i <= m) set(2 * p, L, m, i, v);
    else set(2 * p + 1, m + 1, R, i, v);
    pull(p);
  }
  Node query(int p, int L, int R, int l, int r)
  {
    if (l <= L && R <= r) return tr[p];
    push(p, L, R);
    int m = (L + R) / 2;
    if (r <= m) return query(2 * p, L, m, l, r);
    if (m < l) return query(2 * p + 1, m + 1, R, l, r);
    return merge(query(2 * p, L, m, l, r), query(2 * p + 1, m + 1, R, l, r));
  }
  // 整段能接受就跳过。返回第一个拒绝的位置，全接受返回 0。
  // 拒绝时不能改变统计量。要用单调条件，整段拒绝时某个前缀一定拒绝。
  int find(int p, int L, int R, int l, int r, auto& accept)
  {
    if (l <= L && R <= r && accept(tr[p].sum, tr[p].mx)) return 0;
    if (L == R) return L;
    push(p, L, R);
    int m = (L + R) / 2, x = 0;
    if (l <= m) x = find(2 * p, L, m, l, r, accept);
    // 左半边已经找到就不用看右半边。
    if (!x && m < r) x = find(2 * p + 1, m + 1, R, l, r, accept);
    return x;
  }

  // 下面是平时调用的函数，下标从 1 开始，a[0] 不用。
  // tr 的大小取不小于 n 的最小的 2 的幂再乘 2，节点编号不会超出。
  explicit RangeAddTree(const vector<int>& a)
      : n(ssize(a) - 1), tr(2 * bit_ceil((u64)max(1LL, n)))
  {
    if (n > 0) build(1, 1, n, a);
  }
  void add(int l, int r, int v)
  {
    if (l <= r) add(1, 1, n, l, r, v);
  }
  void set(int i, int v) { set(1, 1, n, i, v); }
  int sum(int l, int r) { return l <= r ? query(1, 1, n, l, r).sum : 0; }
  int maximum(int l, int r) { return l <= r ? query(1, 1, n, l, r).mx : -inf; }
  // 按从左到右的次序试整段，返回最后接受的位置。
  int walk(int l, int r, auto accept)
  {
    if (l > r) return l - 1;
    int x = find(1, 1, n, l, r, accept);
    return x ? x - 1 : r;
  }
  int max_right(int l, int r, int k)
  {
    auto buy = [&](int x, int)
    {
      if (x > k) return false;
      k -= x;
      return true;
    };
    return walk(l, r, buy);
  }
};
#endif
