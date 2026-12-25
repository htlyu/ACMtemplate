// 输入 n,q 和 q 个区间 [l,r]，依次翻转初始排列 1..n，输出最终排列。
#include <bits/stdc++.h>
using namespace std;

#define int long long
const int inf = 4e18;

// 伸展树存序列：翻转一段，按位置取值。
// 树上从左到右就是序列顺序，首尾各多放一个哨兵（占位的点）。
struct SplaySequence
{
  // ch 是左右孩子，fa 是父亲，siz 是子树点数，val 是这一项的值。
  // rev 是懒标记：本点已经翻过，两个孩子还欠一次翻转。
  struct Node
  {
    // 用 32 位存，省内存也更快。
    int32_t ch[2], fa, siz;
    int val;
    bool rev;
  };
  // 编号 0 是空点。初始的第 i 项是 i+1 号点。
  vector<Node> tr;
  int root;
  // a 里有第 0 项占位，加上两个哨兵，正好多要 2 个点。
  // a 完全为空时也要 3 个点：空点和两个哨兵。
  explicit SplaySequence(const vector<int>& a) : tr(max<int>(3, ssize(a) + 2))
  {
    // 1 号是左哨兵，last 号是右哨兵。
    int last = ssize(tr) - 1;
    for (int i = 2; i < last; ++i) tr[i].val = a[i - 1];
    root = build(1, last, 0);
  }
  // 换题改这里：子树要存和、最大值等，在 pull 里用两个孩子重算。
  // 存最大值时，要先把 0 号空点的最大值设成 -inf。
  void pull(int p) { tr[p].siz = tr[tr[p].ch[0]].siz + tr[tr[p].ch[1]].siz + 1; }
  // 换题改这里：给整棵子树 p 打标记，本点马上改，孩子先欠着。
  void apply(int p)
  {
    if (!p) return;
    swap(tr[p].ch[0], tr[p].ch[1]);
    tr[p].rev ^= 1;
  }
  // 把欠着的标记交给两个孩子，往下走之前调用。
  void push(int p)
  {
    if (!tr[p].rev) return;
    apply(tr[p].ch[0]);
    apply(tr[p].ch[1]);
    tr[p].rev = false;
  }
  // 用 l 到 r 号点建一棵平衡的树，中间的点当根，返回根。
  int build(int l, int r, int fa)
  {
    if (l > r) return 0;
    int p = (l + r) / 2;
    tr[p].fa = fa;
    tr[p].ch[0] = build(l, p - 1, p);
    tr[p].ch[1] = build(p + 1, r, p);
    pull(p);
    return p;
  }
  // x 是父亲的哪个孩子：0 左，1 右。
  int side(int x) { return tr[tr[x].fa].ch[1] == x; }
  // 把 x 往上转一层，从左到右的顺序不变。
  void rotate(int x)
  {
    // y 是父亲，z 是祖父，w 是要从 x 换到 y 下面的子树。
    int y = tr[x].fa, z = tr[y].fa, d = side(x), w = tr[x].ch[!d];
    // y 是根时 z 为 0。0 号空点不能有孩子，所以跳过。
    if (z) tr[z].ch[side(y)] = x;
    tr[x].fa = z;
    tr[y].ch[d] = w;
    tr[w].fa = y;
    tr[x].ch[!d] = y;
    tr[y].fa = x;
    // x 还会接着转，它的信息等 splay 结束时再算。
    pull(y);
  }
  // 把 x 一直转到 top 的下面，top 为 0 就是转到树根。
  void splay(int x, int top)
  {
    while (tr[x].fa != top)
    {
      int y = tr[x].fa;
      // x、y 同向时先转 y，否则先转 x，这样树不会一直很深。
      if (tr[y].fa != top) rotate(side(x) == side(y) ? y : x);
      rotate(x);
    }
    pull(x);
    if (!top) root = x;
  }
  // 返回从左往右第 k 个点，哨兵也算。沿途的标记都已下传。
  int kth(int k)
  {
    int p = root;
    while (true)
    {
      push(p);
      int m = tr[tr[p].ch[0]].siz + 1;
      if (k == m) return p;
      if (k < m) p = tr[p].ch[0];
      else
      {
        k -= m;
        p = tr[p].ch[1];
      }
    }
  }
  // 让第 l 到 r 项恰好组成一棵子树，返回它的根。
  int range(int l, int r)
  {
    // 有左哨兵，第 i 项排第 i+1。把第 l-1 项转到树根，
    // 第 r+1 项转到它下面，后者的左子树就是这一段。
    int x = kth(l);
    splay(x, 0);
    int y = kth(r + 2);
    splay(y, x);
    return tr[y].ch[0];
  }
  // 翻转第 l 到 r 项：给这一段的子树根打标记。
  void reverse(int l, int r) { apply(range(l, r)); }
  // 第 i 项的值。取完要转到根，否则反复走深处会变慢。
  int at(int i)
  {
    int p = kth(i + 1);
    splay(p, 0);
    return tr[p].val;
  }
  // 按顺序导出整个序列，下标从 1 开始。
  vector<int> values()
  {
    // 树可能很深，用栈代替递归。栈里是左边已走完、还没输出的点。
    vector<int> a, stk;
    a.reserve(tr.size());
    int p = root;
    while (p || !stk.empty())
    {
      while (p)
      {
        push(p);
        stk.push_back(p);
        p = tr[p].ch[0];
      }
      p = stk.back();
      stk.pop_back();
      a.push_back(tr[p].val);
      p = tr[p].ch[1];
    }
    // 去掉右哨兵。左哨兵留在 a[0] 占位。
    a.pop_back();
    return a;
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
  iota(a.begin(), a.end(), 0LL);
  SplaySequence tree(a);
  while (q--)
  {
    int l, r;
    cin >> l >> r;
    tree.reverse(l, r);
  }
  a = tree.values();
  for (int i = 1; i <= n; ++i) cout << a[i] << (i == n ? '\n' : ' ');
}
