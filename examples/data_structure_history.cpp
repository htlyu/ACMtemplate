// 输入 n,q、数组和 q 次操作。C l r d 区间加并推进时间，B t 回退并丢弃后续。
// Q l r 查询当前区间和，H l r t 查询时刻 t 的区间和，初始时刻为 0。
#include <bits/stdc++.h>
using namespace std;

#define int long long

// 每次区间加都生成一个新版本，旧版本照样能查区间和。
struct PersistentRangeAdd
{
  // ls、rs 是左右孩子的编号，节点很多，用 int32_t 省内存。
  // tag 是整段每个数都加的量，sum 是这一段一共增加了多少，
  // sum 含本层的 tag，不含祖先的 tag。
  struct Node
  {
    int32_t ls, rs;
    int tag, sum;
  };
  int n;
  // 0 号点是空树，表示没有任何增量，孩子还是 0 号。
  // deque 加长时不搬动旧元素，省内存，已有的引用也不会失效。
  deque<Node> tr{{}};
  // root[v] 是版本 v 的根，pre 是初始数组的前缀和，全 0 时为空。
  vector<int> root{0}, pre;

  PersistentRangeAdd(int n) : n(n) {}
  PersistentRangeAdd(const vector<int>& a) : n(ssize(a) - 1), pre(a.size())
  {
    for (int i = 1; i <= n; ++i) pre[i] = pre[i - 1] + a[i];
  }
  // 在版本 version 上给第 l 到 r 项都加 v，返回新版本号。
  int add(int version, int l, int r, int v)
  {
    root.push_back(modify(root[version], 1, n, l, r, v));
    return ssize(root) - 1;
  }
  // 版本 version 里第 l 到 r 项的和：增加的量，再加初始的和。
  int sum(int version, int l, int r) const
  {
    int s = query(root[version], 1, n, l, r);
    return pre.empty() ? s : s + pre[r] - pre[l - 1];
  }

  // 节点 p 管 [L, R]，给其中落在 [l, r] 里的数加 v，返回新节点。
  int modify(int p, int L, int R, int l, int r, int v)
  {
    // 复制旧节点再改，旧版本不受影响。
    int q = tr.size(), m = (L + R) / 2;
    tr.push_back(tr[p]);
    Node& t = tr[q];
    // 换题改这里：这一段有几个数被加到，和就多几个 v。
    t.sum += v * (min(r, R) - max(l, L) + 1);
    if (l <= L && R <= r)
    {
      t.tag += v;
      return q;
    }
    if (l <= m) t.ls = modify(t.ls, L, m, l, r, v);
    if (m < r) t.rs = modify(t.rs, m + 1, R, l, r, v);
    return q;
  }
  // 返回节点 p 里落在 [l, r] 的那些数一共增加了多少。
  int query(int p, int L, int R, int l, int r) const
  {
    const Node& t = tr[p];
    if (!p || (l <= L && R <= r)) return t.sum;
    // 换题改这里：标记没有下传，先补上它对这部分的贡献。
    int s = t.tag * (min(r, R) - max(l, L) + 1), m = (L + R) / 2;
    if (l <= m) s += query(t.ls, L, m, l, r);
    if (m < r) s += query(t.rs, m + 1, R, l, r);
    return s;
  }
};

// 主程序
signed main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int n, q;
  cin >> n >> q;
  vector<int> a(n + 1);
  for (int i = 1; i <= n; ++i) cin >> a[i];
  PersistentRangeAdd tree(a);
  vector<int> versions{0};
  while (q--)
  {
    char op;
    int l, r, d, t;
    cin >> op;
    if (op == 'B')
    {
      cin >> t;
      versions.resize(t + 1);
    }
    else if (op == 'C')
    {
      cin >> l >> r >> d;
      versions.push_back(tree.add(versions.back(), l, r, d));
    }
    else
    {
      cin >> l >> r;
      int version = versions.back();
      if (op == 'H')
      {
        cin >> t;
        version = versions[t];
      }
      cout << tree.sum(version, l, r) << '\n';
    }
  }
}
