#ifndef ACM_DATA_STRUCTURE_PERSISTENT_RANGE_ADD_FAST
#define ACM_DATA_STRUCTURE_PERSISTENT_RANGE_ADD_FAST
namespace fast
{
// 每次区间加都生成一个新版本，旧版本照样能查区间和。
struct PersistentRangeAdd
{
  // tag 是整段每个数都加的量，sum 是这一段一共增加了多少。
  // left、right 是左右孩子的编号，0 号点表示没有任何增量。
  // 编号用 32 位存，省内存也更快。
  struct Node
  {
    int32_t left, right;
    int tag, sum;
  };
  deque<Node> tr{{}};
  // root[v] 是版本 v 的根，也用 32 位存。pre 是初始数组的前缀和。
  vector<int32_t> root{0};
  vector<int> pre;
  int n;

  PersistentRangeAdd(int n) : n(n) {}
  PersistentRangeAdd(const vector<int>& a) : pre(a.size()), n(ssize(a) - 1)
  {
    for (int i = 1; i <= n; ++i) pre[i] = pre[i - 1] + a[i];
  }
  // 加 0 不会改变任何数，新版本直接共用旧根。
  int add(int version, int l, int r, int v)
  {
    int p = root[version];
    root.push_back(v ? modify(p, 1, n, l, r, v) : p);
    return ssize(root) - 1;
  }
  int sum(int version, int l, int r) const
  {
    return (pre.empty() ? 0 : pre[r] - pre[l - 1]) + query(root[version], 1, n, l, r);
  }

  // 复制一路经过的节点再改，旧节点不动。树里只存增量。
  // 节点 p 管 [L, R]。要改的 [l, r] 每层都裁短，始终落在 [L, R] 内。
  int modify(int p, int L, int R, int l, int r, int v)
  {
    int q = tr.size();
    auto& t = tr.emplace_back(tr[p]);
    t.sum += v * (r - l + 1);
    if (l == L && r == R) t.tag += v;
    else
    {
      int m = (L + R) / 2;
      if (l <= m) t.left = modify(t.left, L, m, l, min(m, r), v);
      if (m < r) t.right = modify(t.right, m + 1, R, max(m + 1, l), r, v);
    }
    return q;
  }
  int query(int p, int L, int R, int l, int r) const
  {
    if (!p) return 0;
    auto& t = tr[p];
    if (l == L && r == R) return t.sum;
    // 只查一部分：先算本层标记对这部分的贡献，再问孩子。
    int s = t.tag * (r - l + 1);
    int m = (L + R) / 2;
    if (l <= m) s += query(t.left, L, m, l, min(m, r));
    if (m < r) s += query(t.right, m + 1, R, max(m + 1, l), r);
    return s;
  }
};
} // namespace fast
#endif
