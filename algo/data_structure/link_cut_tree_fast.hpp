#ifndef ACM_DATA_STRUCTURE_LINK_CUT_TREE_FAST
#define ACM_DATA_STRUCTURE_LINK_CUT_TREE_FAST
// 动态森林：边加边断边，边改边查两点间的路径。
// 三种版本分别求路径上的和、异或、最小值，默认求和。
enum class LinkCutKind
{
  Sum,
  Xor,
  Min
};
// 懒标记：孩子们的值还欠一次乘 mul 再加 add，本点已经算过。
// 只有求和版有，另外两种版本不存，每个点省 16 字节。
template <bool sum> struct LinkCutTag
{
};
template <> struct LinkCutTag<true>
{
  int mul = 1, add = 0;
};
template <LinkCutKind K = LinkCutKind::Sum> struct LinkCutTree
{
  static constexpr bool sum = K == LinkCutKind::Sum;
  // 实链：树上一段从上往下的路径。每条实链用一棵伸展树存，
  // 叫辅助树，从左到右就是从浅到深。Node 是其中一个点。
  struct Node : LinkCutTag<sum>
  {
    // ans 是以本点为根的辅助树里，所有点的和（或异或、最小值）。
    int ans = 0;
    // val 是本点自己的值。
    int val = 0;
    // ch 是左右孩子。siz 是辅助树点数，all 还算上虚边挂着的点。
    // fa 为正：辅助树里的父亲。
    // fa 为负：本链顶端在原树的父亲，取反得到点号，叫虚边。
    // 用 32 位存，省内存也更快。
    int32_t ch[2]{}, fa = 0, siz = 1, all = 1;
    // rev 表示本点的左右孩子还没交换。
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
    for (int i = 1; i < ssize(a); ++i) tr[i].val = tr[i].ans = input(a[i]);
  }
  // 用左右孩子重算本点的 siz 和 ans。
  void pull(int x)
  {
    auto &t = tr[x], &l = tr[t.ch[0]], &r = tr[t.ch[1]];
    t.siz = l.siz + 1 + r.siz;
    if constexpr (K == LinkCutKind::Sum) t.ans = l.ans + t.val + r.ans;
    if constexpr (K == LinkCutKind::Xor) t.ans = l.ans ^ t.val ^ r.ans;
    if constexpr (K == LinkCutKind::Min) t.ans = min({l.ans, t.val, r.ans});
  }
  // 把输入的数化到 0 至 mod-1，mod 为 0 时原样返回。
  int input(int x) const
  {
    if (!mod) return x;
    x %= mod;
    return x < 0 ? x + mod : x;
  }
  // 计算途中取模。有模数时 x 不会是负数，比 mod 小就省掉除法。
  int norm(int x) const { return !mod || x < mod ? x : x % mod; }
  // 把 x 这棵辅助树里的每个值都乘 m 再加 b。
  void apply(int x, int m, int b)
  {
    auto& t = tr[x];
    t.val = norm(t.val * m + b);
    // 没有孩子，就不用留懒标记。
    if (t.siz == 1)
    {
      t.ans = t.val;
      return;
    }
    // pull 里没取模，所以先把 ans 变小再乘。
    t.ans = norm(norm(t.ans) * m + t.siz * b);
    // 把新操作并进旧标记。
    t.mul = norm(t.mul * m);
    t.add = norm(t.add * m + b);
  }
  // 把欠着的翻转和乘加交给孩子。
  void push(int x)
  {
    auto& t = tr[x];
    if (t.rev)
    {
      t.rev = false;
      swap(t.ch[0], t.ch[1]);
      for (int v : t.ch)
        if (v) tr[v].rev ^= 1;
    }
    if constexpr (sum)
      if (t.mul != 1 || t.add)
      {
        for (int v : t.ch)
          if (v) apply(v, t.mul, t.add);
        t.mul = 1, t.add = 0;
      }
  }
  // 把 x 往上转一层，从左到右的顺序不变。
  void rotate(int x)
  {
    auto& a = tr[x];
    int y = a.fa;
    auto& b = tr[y];
    // z 是祖父，d 表示 x 是 y 的哪个孩子，w 是要换手的子树。
    int z = b.fa, d = b.ch[1] == x, w = a.ch[!d];
    if (z > 0) tr[z].ch[tr[z].ch[1] == y] = x;
    a.fa = z, b.fa = x;
    if (w) tr[w].fa = y;
    a.ch[!d] = y, b.ch[d] = w;
    // x 接管整块，y 失去 x 那块，但收回中间的 w。
    int all = b.all;
    b.all = all - a.all + tr[w].all;
    a.all = all;
    a.siz = b.siz, a.ans = b.ans;
    pull(y);
  }
  // 把 x 转到所在辅助树的根。
  Node& splay(int x)
  {
    auto& a = tr[x];
    if (a.fa <= 0) push(x);
    while (a.fa > 0)
    {
      int y = a.fa, z = tr[y].fa;
      // 旋转前从上到下清标记。更上层的标记管整块，转完仍有效。
      if (z > 0) push(z);
      push(y);
      push(x);
      // 三点同向就先转 y，否则先转 x，这样树不容易变得太深。
      if (z > 0) rotate((tr[y].ch[1] == x) == (tr[z].ch[1] == y) ? y : x);
      rotate(x);
    }
    return a;
  }
  // 让根到 x 的路径成为一条实链，返回其辅助树的根。
  // flip 为真时翻转这条链，x 就成了整棵树的根。
  int access(int x, bool flip = false)
  {
    int p = 0;
    for (; x; x = -tr[x].fa)
    {
      // x 下面原来的链 v 改成虚边，换上刚处理完的链 p。
      // 虚实互换不改变 all，所以不用重算它。
      auto& t = splay(x);
      int v = exchange(t.ch[1], p);
      if (v) tr[v].fa = -x;
      if (p) tr[p].fa = x;
      if (v || p) pull(x);
      p = x;
    }
    tr[p].rev = flip;
    return p;
  }
  // 让 x 当整棵树的根。
  void make_root(int x) { access(x, true); }
  // 取出 x 到 y 的路径，返回其辅助树的根，不连通返回 0。
  // flip 为真时 x 会变成根。
  int expose(int x, int y, bool flip = true)
  {
    int p = access(x, flip), q = access(y);
    // p 就是 q，或被挂到了别的点下面，说明 x、y 在同一棵树。
    if (p == q || tr[p].fa) return q;
    // 不连通，撤销还没传下去的翻转，根保持不变。
    tr[p].rev = false;
    return 0;
  }
  // 按当前的根求最近公共祖先，不换根。不连通返回 0。
  // 根到 x 已是实链。y 往上走，最后接到这条链的点就是答案，
  // 它也正好是 expose 返回的辅助树的根。
  int lca(int x, int y) { return expose(x, y, false); }
  bool connected(int x, int y) { return lca(x, y); }
  // 先让 x 当它那棵树的根，再整棵接到 y 下面，y 那边的根不变。
  bool link(int x, int y)
  {
    int p = access(x), q = access(y);
    if (p == q || tr[p].fa) return false;
    tr[p].rev = true;
    // 翻转后 x 最浅，没有左孩子，正好放 y 到根的那条链。
    auto& t = splay(x);
    t.ch[0] = q;
    tr[q].fa = x;
    t.all += tr[q].all;
    pull(x);
    return true;
  }
  // 断开 x 与父亲。左子树是 x 的所有祖先，整块切下。
  bool cut_parent(int x)
  {
    if (access(x) != x) splay(x);
    int u = exchange(tr[x].ch[0], 0);
    if (!u) return false;
    tr[u].fa = 0;
    tr[x].all -= tr[u].all;
    pull(x);
    return true;
  }
  // 路径只有两个点才是相邻。此时 x 是根，y 的父亲就是 x。
  bool cut(int x, int y) { return path_size(x, y) == 2 && cut_parent(y); }
  void set(int x, int v)
  {
    splay(x).val = input(v);
    pull(x);
  }
  int get(int x) { return splay(x).val; }
  // 路径上的和（或异或、最小值），不连通返回空。
  optional<int> query(int x, int y)
  {
    if (int u = expose(x, y)) return norm(tr[u].ans);
    return {};
  }
  // 路径上每个值乘 m 再加 b，不连通返回 false。
  bool path_affine(int x, int y, int m, int b)
    requires(sum)
  {
    int p = expose(x, y);
    if (p) apply(p, input(m), input(b));
    return p;
  }
  bool path_add(int x, int y, int v)
    requires(sum)
  {
    return path_affine(x, y, 1, v);
  }
  // 根是最浅的点，一直往左走。最后要 splay，否则会变慢。
  int find_root(int x)
  {
    x = access(x);
    while (tr[x].ch[0])
    {
      x = tr[x].ch[0];
      push(x);
    }
    splay(x);
    return x;
  }
  int path_size(int x, int y) { return tr[expose(x, y)].siz; }
  // 从 x 到 y 的第 k 个点，端点也算。断开或越界返回 0。
  int path_kth(int x, int y, int k)
  {
    int p = expose(x, y);
    if (k < 1 || k > tr[p].siz) return 0;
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
  int component_size(int x) { return tr[access(x)].all; }
  // 整块点数减去左边，左边是祖先和它们别的分支。
  int subtree_size(int x)
  {
    auto& t = splay(x);
    return t.all - tr[t.ch[0]].all;
  }
  // 边 x-y 两侧点数的乘积，没有这条边返回空。
  optional<int> edge_product(int x, int y)
  {
    int p = expose(x, y);
    if (tr[p].siz != 2) return {};
    // 辅助树里只有 x 和 y。不是根的那个点，all 就是它那侧的点数。
    int a = tr[p == x ? y : x].all;
    return a * (tr[p].all - a);
  }
};
using LinkCutXor = LinkCutTree<LinkCutKind::Xor>;
using LinkCutMin = LinkCutTree<LinkCutKind::Min>;
#endif
