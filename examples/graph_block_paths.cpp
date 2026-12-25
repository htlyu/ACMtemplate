// 读 n m q、n 个点权及 m 条无向边。C u w 修改点权，A u v 求所有简单路径
// 上出现的最小点权，M u v 求必经点数（含端点）。不连通时分别输出 NA 和 0。
#include <bits/stdc++.h>
using namespace std;

#define int long long
const int inf = 4e18;

// 圆方树加重链剖分。原来的点叫圆点，编号 1 到 n。
// 每个点双建一个方点，编号从 n+1 到 tot，和点双里的圆点相连。
struct BlockCutPaths
{
  int n, tot;
  // w 是点权。fa、dep 是圆方树上的父亲、深度。
  // 重儿子是子树最大的孩子，一路跟着它走连成重链。top 是链顶。
  // pos[x] 是 x 的新编号，同一条重链上的编号连续。
  vector<int> w, fa, dep, top, pos;
  // 线段树 tree 只放圆点，父亲相同的圆点挨着放，leaf[u] 是 u 的位置。
  // 新编号为 i 的点，孩子里的圆点占位置 beg[i] 到 beg[i+1]-1。
  vector<int> leaf, beg, tree;

  // 求点双，建圆方树。返回树上所有点，孩子总排在父亲前面。
  vector<int> tarjan(const vector<array<int, 2>>& edges)
  {
    // u 的邻居连续存在 adj 的 head[u] 到 head[u+1]-1。
    // 先求出每一段的末尾，再从末尾往前填，填完 head 就是开头。
    vector<int> head(n + 2), adj(2 * edges.size());
    for (auto [u, v] : edges) ++head[u], ++head[v];
    partial_sum(head.begin(), head.end(), head.begin());
    for (auto [u, v] : edges) adj[--head[u]] = v, adj[--head[v]] = u;

    // Tarjan 求点双。dfn[u] 是 u 第几个被访问，low[u] 是 u 的子树
    // 能连回的最小 dfn。pre 是 DFS 父亲，cur[u] 是下一个要看的邻居。
    // stk 存还没定下父亲的点，ord 是最后要返回的顺序。
    vector<int> dfn(n + 1), low(n + 1), pre(n + 1), cur = head, stk, ord;
    ord.reserve(2 * n);
    int tim = 0;
    auto enter = [&](int u, int p)
    {
      dfn[u] = low[u] = ++tim;
      pre[u] = p;
      stk.push_back(u);
    };
    // 用循环代替递归，链很长也不会爆栈。u 是当前所在的点。
    for (int r = 1; r <= n; ++r)
    {
      if (dfn[r]) continue;
      enter(r, 0);
      for (int u = r; u;)
      {
        if (cur[u] < head[u + 1])
        {
          int v = adj[cur[u]++];
          if (dfn[v]) low[u] = min(low[u], dfn[v]);
          else
          {
            enter(v, u);
            u = v;
          }
          continue;
        }
        // u 的边看完了，退回父亲 p。
        int p = pre[u];
        if (p) low[p] = min(low[p], low[u]);
        // 子树绕不过 p：栈里从 u 到栈顶的点加上 p 是一个点双。
        if (p && low[u] == dfn[p])
        {
          fa[++tot] = p;
          // 一直弹到 u 也认了新方点 tot 做父亲为止。
          while (fa[u] != tot)
          {
            int x = stk.back();
            stk.pop_back();
            fa[x] = tot;
            ord.push_back(x);
          }
          ord.push_back(tot);
        }
        u = p;
      }
      stk.pop_back();
      ord.push_back(r);
    }
    return ord;
  }

  BlockCutPaths(const vector<int>& a, const vector<array<int, 2>>& edges)
      : n(ssize(a) - 1), tot(n), w(a), fa(2 * n + 1), dep(2 * n + 1), top(2 * n + 1),
        pos(2 * n + 1), leaf(n + 1), tree(2 * n + 1)
  {
    // 重链剖分。顺着 ord 求子树大小和重儿子，倒着 ord 从上往下编号。
    auto ord = tarjan(edges);
    vector<int> siz(tot + 1, 1), son(tot + 1);
    siz[0] = 0;
    for (int x : ord)
    {
      int p = fa[x];
      if (!p) continue;
      siz[p] += siz[x];
      if (siz[x] > siz[son[p]]) son[p] = x;
    }
    int k = 0;
    for (int i = tot - 1; i >= 0; --i)
    {
      int x = ord[i];
      dep[x] = dep[fa[x]] + 1;
      // x 是链顶才往下走，把整条重链依次编号。
      if (son[fa[x]] == x) continue;
      for (int y = x; y; y = son[y]) top[y] = x, pos[y] = ++k;
    }

    // 圆点按父亲的编号排好，放进线段树。
    beg.resize(tot + 2);
    for (int u = 1; u <= n; ++u) ++beg[pos[fa[u]]];
    partial_sum(beg.begin(), beg.end(), beg.begin());
    for (int u = 1; u <= n; ++u) leaf[u] = --beg[pos[fa[u]]];
    for (int u = 1; u <= n; ++u) tree[leaf[u] + n] = w[u];
    for (int i = n - 1; i > 0; --i) tree[i] = pull(tree[2 * i], tree[2 * i + 1]);
  }

  // 换题改这里：两部分点权怎样合并。query 和 minimum 里 ans 的
  // 初值 inf 要一起换，求和换 0，求最大值换 -inf。
  static int pull(int x, int y) { return min(x, y); }
  // 重链上编号 l 到 r 的一段，其中所有方点的孩子的最小权。
  // 进循环后 l、r 改成线段树里的范围，含 l 不含 r。
  int query(int l, int r) const
  {
    int ans = inf;
    for (l = beg[l] + n, r = beg[r + 1] + n; l < r; l /= 2, r /= 2)
    {
      if (l & 1) ans = pull(ans, tree[l++]);
      if (r & 1) ans = pull(ans, tree[--r]);
    }
    return ans;
  }

  // 圆方树上的最近公共祖先，不连通时两边都跳到 0，返回 0。
  int lca(int u, int v) const
  {
    for (; top[u] != top[v]; u = fa[top[u]])
      if (dep[top[u]] < dep[top[v]]) swap(u, v);
    return dep[u] < dep[v] ? u : v;
  }
  // 路径上圆点和方点交替出现，圆点个数是边数的一半加 1。
  int mandatory(int u, int v) const
  {
    int l = lca(u, v);
    return l ? (dep[u] + dep[v] - 2 * dep[l]) / 2 + 1 : 0;
  }
  // 把 u 的点权改成 x，就是线段树的单点修改。
  void set(int u, int x)
  {
    w[u] = x;
    int i = leaf[u] + n;
    tree[i] = x;
    for (i /= 2; i; i /= 2) tree[i] = pull(tree[2 * i], tree[2 * i + 1]);
  }
  // 路径上每个方点的孩子都算进来，再补上最高的圆点。
  optional<int> minimum(int u, int v) const
  {
    int ans = inf;
    for (; top[u] != top[v]; u = fa[top[u]])
    {
      if (dep[top[u]] < dep[top[v]]) swap(u, v);
      ans = pull(ans, query(pos[top[u]], pos[u]));
    }
    if (!u) return nullopt;
    if (dep[u] > dep[v]) swap(u, v);
    ans = pull(ans, query(pos[u], pos[v]));
    // u 是最近公共祖先。它是方点时，最高的圆点是它的父亲。
    return pull(ans, w[u > n ? fa[u] : u]);
  }
};

// 主程序
signed main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int n, m, q;
  cin >> n >> m >> q;
  vector<int> w(n + 1);
  for (int i = 1; i <= n; ++i) cin >> w[i];
  vector<array<int, 2>> edges(m);
  for (auto& [u, v] : edges) cin >> u >> v;
  BlockCutPaths paths(w, edges);
  while (q--)
  {
    char op;
    int u, v;
    cin >> op >> u >> v;
    if (op == 'C') paths.set(u, v);
    else if (op == 'M') cout << paths.mandatory(u, v) << '\n';
    else
    {
      auto ans = paths.minimum(u, v);
      if (ans) cout << *ans << '\n';
      else cout << "NA\n";
    }
  }
}
