// 动态树路径仿射更新。输入 n,q 和树的 n-1 条边，点权初始为 1，模 51061。
// + x y v 路径加，* x y v 路径乘，/ x y 查询和，- x y u v 将边 xy 换为 uv。
#include <bits/stdc++.h>
using namespace std;

#define int long long
const int inf = 4e18;

// 动态森林：边加边断边，边改边查两点间的路径。
// 三种版本分别求路径上的和、异或、最小值，默认求和。
enum class LinkCutKind
{
  Sum,
  Xor,
  Min
};
template <LinkCutKind K = LinkCutKind::Sum> struct LinkCutTree
{
  // 实链：树上一段从上往下的路径。每条实链用一棵伸展树存，
  // 从左到右就是从浅到深。没进实链的孩子叫虚儿子。
  struct Node
  {
    // 点号和点数用 32 位存，省内存也更快。ch 是伸展树里的左右孩子。
    // fa 是伸展树里的父亲。伸展树的根则记本链顶端在原树的父亲。
    int32_t ch[2]{}, fa = 0;
    // siz 是伸展树中本点子树的点数。vir 是虚儿子那边的总点数。
    // all 是 siz 再加上这些点的 vir。
    int32_t siz = 1, vir = 0, all = 1;
    // val 是本点的值，ans 是伸展树中本点子树的和（或异或、最小值）。
    int val = 0, ans = 0;
    // 懒标记：本点已经算过，孩子还欠一次乘 mul 加 add、一次翻转。
    int mul = 1, add = 0;
    bool rev = false;
  };
  vector<Node> tr;
  int mod;
  explicit LinkCutTree(int n, int mod = 0) : tr(n + 1), mod(mod)
  {
    // 0 号点代表空，点数为 0，最小值取无穷大。
    tr[0].siz = tr[0].all = 0;
    if (K == LinkCutKind::Min) tr[0].ans = inf;
  }
  explicit LinkCutTree(const vector<int>& a, int mod = 0) : LinkCutTree(ssize(a) - 1, mod)
  {
    for (int i = 1; i < ssize(a); ++i) tr[i].val = tr[i].ans = norm(a[i]);
  }
  // 把 x 化到 0 至 mod-1，mod 为 0 表示不取模。
  int norm(int x)
  {
    if (!mod) return x;
    x %= mod;
    return x < 0 ? x + mod : x;
  }
  void pull(int x)
  {
    auto &t = tr[x], &l = tr[t.ch[0]], &r = tr[t.ch[1]];
    t.siz = l.siz + r.siz + 1;
    t.all = l.all + r.all + t.vir + 1;
    // 换题改这里：怎样把左段、本点、右段合成一段。
    if constexpr (K == LinkCutKind::Sum) t.ans = l.ans + t.val + r.ans;
    if constexpr (K == LinkCutKind::Xor) t.ans = l.ans ^ t.val ^ r.ans;
    if constexpr (K == LinkCutKind::Min) t.ans = min({l.ans, t.val, r.ans});
  }
  // 换题改这里：整段每个值乘 m 再加 b，答案和懒标记怎么变。
  void apply(int x, int m, int b)
  {
    auto& t = tr[x];
    t.val = norm(t.val * m + b);
    // pull 里没取模，所以先把 ans 变小再乘。
    t.ans = norm(norm(t.ans) * m + t.siz * b);
    t.mul = norm(t.mul * m);
    t.add = norm(t.add * m + b);
  }
  void reverse(int x)
  {
    swap(tr[x].ch[0], tr[x].ch[1]);
    tr[x].rev ^= 1;
  }
  // 把欠着的翻转和乘加交给孩子。
  void push(int x)
  {
    auto& t = tr[x];
    if (t.rev)
    {
      for (int v : t.ch)
        if (v) reverse(v);
      t.rev = false;
    }
    if (t.mul != 1 || t.add)
    {
      for (int v : t.ch)
        if (v) apply(v, t.mul, t.add);
      t.mul = 1, t.add = 0;
    }
  }
  // 父亲的两个孩子都不是 x，x 就是所在伸展树的根。
  bool is_root(int x)
  {
    auto& f = tr[tr[x].fa];
    return f.ch[0] != x && f.ch[1] != x;
  }
  // 把 x 往上转一层，从左到右的顺序不变。
  // k 表示 x 是 y 的左孩子（0）还是右孩子（1），w 从 x 下面换到 y 下面。
  // x 的 pull 留到 splay 最后做一次。
  void rotate(int x)
  {
    int y = tr[x].fa, z = tr[y].fa;
    int k = tr[y].ch[1] == x, w = tr[x].ch[!k];
    if (!is_root(y)) tr[z].ch[tr[z].ch[1] == y] = x;
    tr[x].fa = z, tr[x].ch[!k] = y;
    tr[y].fa = x, tr[y].ch[k] = w;
    if (w) tr[w].fa = y;
    pull(y);
  }
  // 把 x 转到所在伸展树的根。
  void splay(int x)
  {
    push(x);
    while (!is_root(x))
    {
      int y = tr[x].fa, z = tr[y].fa;
      bool top = is_root(y);
      // 旋转前从上到下清标记。更上层的标记管整块，转完仍有效。
      if (!top) push(z);
      push(y);
      push(x);
      // 三点同向先转 y，否则先转 x，这样树不容易变得太深。
      if (!top) rotate((tr[y].ch[0] == x) == (tr[z].ch[0] == y) ? y : x);
      rotate(x);
    }
    pull(x);
  }
  // 让根到 x 的路径成为一条实链，x 在最下面。
  // 返回最后接上的点，求最近公共祖先时用。
  int access(int x)
  {
    int p = 0;
    for (; x; p = x, x = tr[x].fa)
    {
      splay(x);
      // x 下面原来的链变成虚儿子，换上刚处理完的链 p。
      tr[x].vir += tr[tr[x].ch[1]].all - tr[p].all;
      tr[x].ch[1] = p;
      pull(x);
    }
    return p;
  }
  // 让 x 当整棵树的根：翻转根到 x 的路径，x 就成了最浅的点。
  void make_root(int x)
  {
    access(x);
    splay(x);
    reverse(x);
  }
  // 取出 x 到 y 的路径：x 当根，整条路径在以 y 为根的伸展树里。
  // 不连通返回 false，根不变。
  bool split(int x, int y)
  {
    make_root(x);
    access(y);
    splay(y);
    // x 本来没有父亲。连通时它会被接到 y 那边，父亲不再是 0。
    if (x == y || tr[x].fa) return true;
    reverse(x);
    return false;
  }
  // 按当前的根求最近公共祖先，不连通返回 0。
  // 根到 x 已是实链。y 往上走，接到这条链的哪个点，答案就是谁。
  int lca(int x, int y)
  {
    access(x);
    splay(x);
    int p = access(y);
    splay(y);
    // 判断连通的道理同 split，只是不换根。
    return x == y || tr[x].fa ? p : 0;
  }
  bool connected(int x, int y) { return lca(x, y); }
  // 先让 x 当它那棵树的根，再整棵接到 y 下面，y 那边的根不变。
  bool link(int x, int y)
  {
    if (connected(x, y)) return false;
    make_root(x);
    // y 此时是伸展树的根，改它的 vir 不用再更新别的点。
    tr[x].fa = y;
    tr[y].vir += tr[x].all;
    pull(y);
    return true;
  }
  // 断开 x 与父亲。左子树是 x 的所有祖先，整块切下。
  bool cut_parent(int x)
  {
    access(x);
    splay(x);
    int l = tr[x].ch[0];
    if (!l) return false;
    tr[x].ch[0] = tr[l].fa = 0;
    pull(x);
    return true;
  }
  // 路径只有两个点才是相邻。此时 x 是根，y 的父亲就是 x。
  bool cut(int x, int y) { return path_size(x, y) == 2 && cut_parent(y); }
  void set(int x, int v)
  {
    splay(x);
    tr[x].val = norm(v);
    pull(x);
  }
  int get(int x)
  {
    splay(x);
    return tr[x].val;
  }
  // 路径上的和（或异或、最小值），不连通返回空。
  optional<int> query(int x, int y)
  {
    if (!split(x, y)) return {};
    return norm(tr[y].ans);
  }
  // 路径上每个值乘 m 再加 b，不连通返回 false。
  bool path_affine(int x, int y, int m, int b)
    requires(K == LinkCutKind::Sum)
  {
    if (!split(x, y)) return false;
    apply(y, norm(m), norm(b));
    return true;
  }
  bool path_add(int x, int y, int v)
    requires(K == LinkCutKind::Sum)
  {
    return path_affine(x, y, 1, v);
  }
  // 根是最浅的点，一直往左走。最后要 splay，否则会变慢。
  int find_root(int x)
  {
    access(x);
    splay(x);
    while (tr[x].ch[0])
    {
      push(x);
      x = tr[x].ch[0];
    }
    splay(x);
    return x;
  }
  int path_size(int x, int y) { return split(x, y) ? tr[y].siz : 0; }
  // 从 x 到 y 的第 k 个点，端点也算。断开或越界返回 0。
  int path_kth(int x, int y, int k)
  {
    if (!split(x, y) || k < 1 || k > tr[y].siz) return 0;
    int p = y;
    while (true)
    {
      push(p);
      int i = tr[tr[p].ch[0]].siz + 1;
      if (k == i) break;
      if (k < i) p = tr[p].ch[0];
      else k -= i, p = tr[p].ch[1];
    }
    splay(p);
    return p;
  }
  int component_size(int x)
  {
    access(x);
    splay(x);
    return tr[x].all;
  }
  // access 之后 x 的孩子全是虚儿子。
  int subtree_size(int x)
  {
    access(x);
    return tr[x].vir + 1;
  }
  // 边 x-y 两侧点数的乘积，没有这条边返回空。
  optional<int> edge_product(int x, int y)
  {
    if (path_size(x, y) != 2) return {};
    // 伸展树里只有 x 和 y，x 是 y 的左孩子，all 就是 x 那侧的点数。
    int a = tr[x].all;
    return a * (tr[y].all - a);
  }
};
using LinkCutXor = LinkCutTree<LinkCutKind::Xor>;
using LinkCutMin = LinkCutTree<LinkCutKind::Min>;

// 主程序
signed main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int n, q;
  cin >> n >> q;
  LinkCutTree tree(vector<int>(n + 1, 1), 51061);
  for (int i = 1; i < n; ++i)
  {
    int u, v;
    cin >> u >> v;
    tree.link(u, v);
  }
  while (q--)
  {
    char op;
    int x, y, u, v;
    cin >> op >> x >> y;
    if (op == '-')
    {
      cin >> u >> v;
      tree.cut(x, y);
      tree.link(u, v);
    }
    else if (op == '/')
    {
      cout << *tree.query(x, y) << '\n';
    }
    else
    {
      cin >> v;
      if (op == '+') tree.path_add(x, y, v);
      else tree.path_affine(x, y, v, 0);
    }
  }
}
