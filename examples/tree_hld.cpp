// 洛谷 P3384。读 n,m,root,mod、点权、树边。操作 1/2 为路径加/求和，
// 3/4 为子树加/求和，输出查询值对 mod 的最小非负余数。
#include <bits/stdc++.h>
using namespace std;

#define int long long
using u64 = unsigned long long;
const int inf = 4e18;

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

// 重链剖分：给点重新编号，把子树和路径变成若干段连续编号。
struct Hld
{
  // parent 是父亲，depth 是深度（根为 0），top 是所在链的最上端。
  // in 是新编号，out 是子树里最大的新编号，rev 由新编号查原点。
  // heavy 是子树最大的孩子（重儿子），没有为 0。size 是子树点数。
  int n, root;
  vector<int> parent, depth, top, in, out, rev, heavy, size;
  explicit Hld(const vector<vector<int>>& g = {}, int start = 1)
      : n(g.empty() ? 0 : g.size() - 1), root(n ? start : 0), parent(n + 1), depth(n + 1),
        top(n + 1), in(n + 1), out(n + 1), rev(n + 1), heavy(n + 1), size(n + 1, 1)
  {
    size[0] = 0;
    if (!n) return;
    // 第一遍：一层层往下找点，求父亲和深度。order 里父亲在孩子前面。
    vector<int> order{root};
    order.reserve(n);
    for (int i = 0; i < n; ++i)
    {
      int u = order[i];
      for (int v : g[u])
        if (v != parent[u])
        {
          parent[v] = u;
          depth[v] = depth[u] + 1;
          order.push_back(v);
        }
    }
    // 第二遍：倒着走，孩子都已算完，累加子树大小，选出重儿子。
    for (int i = n - 1; i > 0; --i)
    {
      int u = order[i], p = parent[u];
      size[p] += size[u];
      if (size[u] > size[heavy[p]]) heavy[p] = u;
    }
    // 第三遍：给孩子分编号。u 用掉 in[u]，后面的号依次分给各子树。
    in[root] = 1;
    top[root] = root;
    for (int u : order)
    {
      rev[in[u]] = u;
      out[u] = in[u] + size[u] - 1;
      int id = in[u] + 1;
      // 重儿子最先分，编号紧跟 u，链顶也和 u 相同。
      if (int v = heavy[u])
      {
        in[v] = id;
        top[v] = top[u];
        id += size[v];
      }
      // 其他孩子各自是一条新链的链顶。
      for (int v : g[u])
        if (v != parent[u] && v != heavy[u])
        {
          in[v] = id;
          top[v] = v;
          id += size[v];
        }
    }
  }

  // u 是不是 v 的祖先，u 等于 v 也算。
  bool is_ancestor(int u, int v) const { return in[u] <= in[v] && in[v] <= out[u]; }
  // 向上走 k 步，走过了根返回 0。
  int kth_ancestor(int u, int k) const
  {
    if (k > depth[u]) return 0;
    // d 是目标的深度。链顶比目标还深，就跳到链顶的父亲。
    int d = depth[u] - k;
    while (depth[top[u]] > d) u = parent[top[u]];
    // 目标在这条链上。同链编号连续，从链顶往下几层，编号就加几。
    return rev[in[top[u]] + d - depth[top[u]]];
  }
  // 从 u 往上，找最高的仍满足 ok 的点。
  int highest_ancestor(int u, auto ok) const
  {
    if (!ok(u)) return 0;
    // 链顶的父亲还满足，就整条链跳过去。
    while (parent[top[u]] && ok(parent[top[u]])) u = parent[top[u]];
    // 答案在当前链上，从链顶到 u 二分第一个满足的点。
    int l = in[top[u]], r = in[u];
    while (l < r)
    {
      int mid = (l + r) / 2;
      if (ok(rev[mid])) r = mid;
      else l = mid + 1;
    }
    return rev[l];
  }
  // 把 u 到 v 的路径拆成几段编号区间，逐段调用 f，返回 LCA。
  // 换题改这里：区间操作写在 f 里，边权让 edges 为 true。
  int path(int u, int v, auto f, bool edges = false) const
  {
    // 不同链时，链顶较深的一端处理整段，再跳到链顶的父亲。
    while (top[u] != top[v])
    {
      if (depth[top[u]] < depth[top[v]]) swap(u, v);
      f(in[top[u]], in[u]);
      u = parent[top[u]];
    }
    // 已在同一条链上，靠上的 u 就是 LCA。边权模式不算 u 这个点。
    if (in[u] > in[v]) swap(u, v);
    if (in[u] + edges <= in[v]) f(in[u] + edges, in[v]);
    return u;
  }
  int lca(int u, int v) const
  {
    return path(u, v, [](int, int) {});
  }
};

// 主程序
signed main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int n, m, root, mod;
  cin >> n >> m >> root >> mod;
  vector<int> w(n + 1), a(n + 1);
  for (int i = 1; i <= n; ++i) cin >> w[i];
  vector<vector<int>> g(n + 1);
  for (int i = 1; i < n; ++i)
  {
    int u, v;
    cin >> u >> v;
    g[u].push_back(v);
    g[v].push_back(u);
  }
  Hld h(g, root);
  for (int u = 1; u <= n; ++u) a[h.in[u]] = w[u] % mod;
  RangeAddTree tree(a);
  while (m--)
  {
    int op, x, y = 0, z = 0;
    cin >> op >> x;
    if (op <= 2) cin >> y;
    if (op & 1) cin >> z;
    // 加数换成绝对值最小的同余数，不超过 mod / 2。
    // 题目 mod ≤ 2³⁰，加 10⁵ 次后区间和约 5.4×10¹⁸，long long 装得下。
    z %= mod;
    if (z > mod / 2) z -= mod;
    if (z < -mod / 2) z += mod;
    int sum = 0;
    auto apply = [&](int l, int r)
    {
      if (op & 1) tree.add(l, r, z);
      else sum += tree.sum(l, r);
    };
    if (op <= 2) h.path(x, y, apply);
    else apply(h.in[x], h.out[x]);
    if (!(op & 1)) cout << (sum % mod + mod) % mod << '\n';
  }
}
