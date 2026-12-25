// 动态树上最大权独立集。读 n、q、初始点权和 n-1 条无向边。
// 随后 q 次将点 u 的权值改为 w，每次修改后输出最优值，允许空集。
// 初始和各次最优值需在有符号 64 位内。
#include <bits/stdc++.h>
using namespace std;

#define int long long
const int inf = 4e18;

// 树上最大权独立集，可以随时改一个点的权值。
// 子树最大的孩子叫重儿子，其余孩子叫轻儿子。
// 沿重儿子连成的重链，每条建一棵线段树，节点存 2×2 的转移矩阵。
struct DynamicIndependentSet
{
  // ls、rs、p 是线段树的左右孩子和父亲，没有就是 0。
  // m 是矩阵。由下面的答案推上面的答案，行是上面，列是下面。
  // 0 表示不选那个点，1 表示选。编号用 32 位存，省内存也更快。
  struct Node
  {
    int m[2][2] = {};
    int32_t ls = 0, rs = 0, p = 0;
  };
  // t[1] 到 t[n] 是叶子，编号就是树上的点号，其余是内部节点。
  vector<Node> t;
  // a 是点权，fa 是树上的父亲，top 是所在重链的链顶。
  // rt[链顶] 是这条链的线段树的根。tot 是已用的节点数。
  vector<int> a;
  vector<int32_t> fa, top, rt;
  int tot;
  // 矩阵乘法，把普通乘法里的加换成取最大值，乘换成加。
  void pull(int x)
  {
    auto &l = t[t[x].ls].m, &r = t[t[x].rs].m;
    for (int i = 0; i < 2; i++)
      for (int j = 0; j < 2; j++)
        t[x].m[i][j] = max(l[i][0] + r[0][j], l[i][1] + r[1][j]);
  }
  // 换题改这里：点 u 自己的矩阵，此时还没算轻儿子。
  // 不选 u，重儿子随意，得 0。选 u，重儿子不能选，得 a[u]。
  void init(int u)
  {
    auto& m = t[u].m;
    m[0][0] = m[0][1] = 0;
    m[1][0] = a[u];
    m[1][1] = -inf;
  }
  // 换题改这里：不选 u 的答案加 d0，选 u 的答案加 d1。
  void add(int u, int d0, int d1)
  {
    auto& m = t[u].m;
    m[0][0] += d0;
    m[0][1] += d0;
    m[1][0] += d1;
  }
  // 换题改这里：链顶 u 的子树对父亲两种答案的贡献。
  // 父亲不选，u 随意。父亲选了，u 只能不选。
  pair<int, int> calc(int u) const
  {
    auto& m = t[rt[u]].m;
    int f0 = m[0][0], f1 = m[1][0];
    return {max(f0, f1), f0};
  }
  // 给 c[l..r] 这段链建线段树，返回根。
  int build(const vector<int32_t>& c, int l, int r)
  {
    if (l == r) return c[l];
    int x = ++tot, mid = (l + r) / 2;
    t[x].ls = build(c, l, mid);
    t[x].rs = build(c, mid + 1, r);
    t[t[x].ls].p = t[t[x].rs].p = x;
    pull(x);
    return x;
  }
  // fa、top、rt 多开一格，这样没有点的空树 best 也能返回 0。
  DynamicIndependentSet(const vector<vector<int>>& g, const vector<int>& w)
      : t(2 * g.size()), a(w), fa(g.size() + 1), top(fa), rt(fa), tot(g.size() - 1)
  {
    int n = g.size() - 1;
    // 从 1 号点 BFS，q 里父亲总排在孩子前面。
    vector<int32_t> q{1}, siz(n + 1, 1), son(n + 1), c;
    q.reserve(n + 1);
    for (int i = 0; i < n; i++)
    {
      int u = q[i];
      for (int v : g[u])
        if (v != fa[u]) fa[v] = u, q.push_back(v);
    }
    // 倒着累加子树大小，选出重儿子 son。
    siz[0] = 0;
    for (int i = n - 1; i > 0; i--)
    {
      int u = q[i], f = fa[u];
      siz[f] += siz[u];
      if (siz[u] > siz[son[f]]) son[f] = u;
    }
    // 重儿子接在父亲的链上，其他点各自开一条新链。
    for (int i = 0; i < n; i++)
    {
      int u = q[i];
      top[u] = u == son[fa[u]] ? top[fa[u]] : u;
      init(u);
    }
    // 倒着处理每个链顶，这时整条链的轻儿子都已经算完。
    for (int i = n - 1; i >= 0; i--)
    {
      int u = q[i];
      if (top[u] != u) continue;
      c.clear();
      for (int x = u; x; x = son[x]) c.push_back(x);
      rt[u] = build(c, 0, ssize(c) - 1);
      auto [d0, d1] = calc(u);
      add(fa[u], d0, d1);
    }
  }
  // 把 u 的权值改成 w。每次重算一条链，再跳到链顶的父亲。
  // d0、d1 是 u 的两种答案各变了多少，都没变就不用往上走。
  void set(int u, int w)
  {
    int d0 = 0, d1 = w - a[u];
    a[u] = w;
    while (u && (d0 || d1))
    {
      int head = top[u];
      auto [old0, old1] = calc(head);
      add(u, d0, d1);
      for (int x = t[u].p; x; x = t[x].p) pull(x);
      // 新贡献减旧贡献，就是父亲的矩阵要加的量。
      auto [new0, new1] = calc(head);
      d0 = new0 - old0;
      d1 = new1 - old1;
      u = fa[head];
    }
  }
  // 1 号点所在的链管着整棵树，选不选 1 号点都行。
  int best() const { return calc(1).first; }
};

// 主程序
signed main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  int n, q;
  cin >> n >> q;
  vector<int> w(n + 1);
  for (int i = 1; i <= n; ++i) cin >> w[i];
  vector<vector<int>> g(n + 1);
  for (int i = 1; i < n; ++i)
  {
    int u, v;
    cin >> u >> v;
    g[u].push_back(v);
    g[v].push_back(u);
  }
  DynamicIndependentSet party(g, w);
  while (q--)
  {
    int u, value;
    cin >> u >> value;
    party.set(u, value);
    cout << party.best() << '\n';
  }
}
