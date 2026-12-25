// 输入 n,q 和 q 条操作，初始均为孤点。link x y 将另一个树的根 x 接到 y 下。
// cut x 断开父边，lca x y 输出当前根下的最近公共祖先，不连通为 0。
#include <bits/stdc++.h>
using namespace std;

#define int long long

// 有根森林：接上一棵树、断开父亲、查最近公共祖先。
struct DynamicLca
{
  // 实链：树上一段从上往下的路径。每条实链用一棵伸展树存，
  // 叫辅助树，从左到右就是从浅到深。
  struct Node
  {
    // ch 是辅助树里的左右孩子。fa 一般是辅助树里的父亲。
    // 辅助树的根则存本链顶端在原树的父亲，叫虚父。
    // 用 32 位存，省内存也更快。
    int32_t ch[2]{}, fa = 0;
  };
  vector<Node> tr;
  explicit DynamicLca(int n) : tr(n + 1) {}
  // x 是不是辅助树的根。虚父的两个孩子都不是 x，所以反过来查一次。
  bool is_root(int x) const
  {
    int y = tr[x].fa;
    return tr[y].ch[0] != x && tr[y].ch[1] != x;
  }
  // 把 x 往上转一层，从左到右的顺序不变。
  // d 表示 x 是 y 的左孩子（0）还是右孩子（1），w 从 x 下面换到 y 下面。
  void rotate(int x)
  {
    int y = tr[x].fa, z = tr[y].fa;
    int d = tr[y].ch[1] == x, w = tr[x].ch[!d];
    if (!is_root(y)) tr[z].ch[tr[z].ch[1] == y] = x;
    tr[x].fa = z, tr[x].ch[!d] = y;
    tr[y].fa = x, tr[y].ch[d] = w;
    if (w) tr[w].fa = y;
  }
  // 把 x 转到辅助树的根。
  void splay(int x)
  {
    while (!is_root(x))
    {
      int y = tr[x].fa, z = tr[y].fa;
      // 三点同向先转 y，否则先转 x，这样树不容易变得太深。
      if (!is_root(y)) rotate((tr[y].ch[1] == x) == (tr[z].ch[1] == y) ? y : x);
      rotate(x);
    }
  }
  // 让根到 x 的路径成为一条实链，返回最后处理的点。
  int access(int x)
  {
    int p = 0;
    for (; x; x = tr[x].fa)
    {
      splay(x);
      // 右边是更深的点，换成刚处理完的那条链。
      tr[x].ch[1] = p;
      p = x;
    }
    return p;
  }
  // 根到 x 先成为实链。y 往上走，接到这条链的哪个点，答案就是谁。
  // p 和 q 不同，p 也没有挂到别的点下面，说明不连通。
  int lca(int x, int y)
  {
    int p = access(x), q = access(y);
    return p == q || tr[p].fa ? q : 0;
  }
  // 把根 x 接到 y 下面，已连通或 x 不是根返回 false。
  bool link(int x, int y)
  {
    // lca 里访问过 x。x 若是根，此时既没有父亲也没有左孩子。
    if (lca(x, y) || tr[x].fa || tr[x].ch[0]) return false;
    tr[x].fa = y;
    return true;
  }
  // 断开 x 与父亲，x 本来就是根则返回 false。
  bool cut_parent(int x)
  {
    splay(x);
    int l = tr[x].ch[0], p = tr[x].fa;
    tr[x].ch[0] = tr[x].fa = 0;
    // 左子树是同一条链上的祖先，接过原来的虚父 p。
    if (l) tr[l].fa = p;
    return l || p;
  }
};

// 主程序
signed main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int n, q;
  cin >> n >> q;
  DynamicLca tree(n);
  while (q--)
  {
    string op;
    int x, y;
    cin >> op >> x;
    if (op == "cut") tree.cut_parent(x);
    else
    {
      cin >> y;
      if (op == "link") tree.link(x, y);
      else cout << tree.lca(x, y) << '\n';
    }
  }
}
