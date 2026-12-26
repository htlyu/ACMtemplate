// 子树众数（CF600E）。输入 n、颜色数组（值域 1..n）及 n-1 条边。
// 输出以 1 为根时各子树出现次数最多的所有颜色编号之和。
#include <bits/stdc++.h>
using namespace std;

#define int long long

// 很多棵动态开点的权值线段树，每棵存一袋可重复的数。
// 树用根的编号表示，0 是空树。函数里的 [L, R] 是当前节点管的范围。
// Persistent 为 true 时，操作后旧树仍能用。
template <bool Persistent = false> struct FrequencyForest
{
  struct Node
  {
    // 左右孩子的编号，节点很多，用 int32_t 省内存。
    int32_t ls, rs;
    // 范围内只有一种数时不往下开，直接当叶子，key 就是这个数。
    // 有孩子的节点 key 为 0。
    int key;
    // cnt 是总个数，mx 是最高出现次数。
    int cnt, mx;
  };
  // tr[0] 是空节点，全为 0，不会被修改。
  vector<Node> tr{{}};
  // sum[p] 是出现 mx 次的那些数之和，with_sum 为 false 时不存。
  // spare 存废弃的节点编号，新开节点时先用它们。
  vector<int> sum{0}, spare;
  int n;
  bool with_sum;
  explicit FrequencyForest(int n, bool with_sum = true) : n(n), with_sum(with_sum) {}
  // 换题改这里：叶子 p 存 c 个 x 时的信息。
  void apply(int p, int x, int c)
  {
    tr[p] = {0, 0, x, c, c};
    if (with_sum) sum[p] = x;
  }
  // 换题改这里：怎样由左右孩子算出 p 的信息。
  void pull(int p)
  {
    int a = tr[p].ls, b = tr[p].rs, mx = max(tr[a].mx, tr[b].mx);
    tr[p].cnt = tr[a].cnt + tr[b].cnt;
    tr[p].mx = mx;
    if (with_sum) sum[p] = (tr[a].mx == mx ? sum[a] : 0) + (tr[b].mx == mx ? sum[b] : 0);
  }
  // 返回一个可以改写的节点：能原地改就用 p，否则另取一个。
  int make(int p)
  {
    if (!Persistent && p) return p;
    if (!spare.empty())
    {
      p = spare.back();
      spare.pop_back();
      return p;
    }
    tr.push_back({});
    if (with_sum) sum.push_back(0);
    return tr.size() - 1;
  }
  // 回收节点。要保留旧树时不能回收。
  void del(int p)
  {
    if (!Persistent && p) spare.push_back(p);
  }
  // 把 p 写成叶子，存 c 个 x。减到 0 个就变成空树。
  int leaf(int p, int x, int c)
  {
    if (!c)
    {
      del(p);
      return 0;
    }
    p = make(p);
    apply(p, x, c);
    return p;
  }
  // 把 p 的孩子写成 a、b。
  int join(int p, int a, int b)
  {
    // 两边都空，或者只剩一片叶子，就不需要 p 了。
    if ((!a && !b) || (!a && tr[b].key) || (!b && tr[a].key))
    {
      del(p);
      return a + b;
    }
    p = make(p);
    tr[p].ls = a;
    tr[p].rs = b;
    tr[p].key = 0;
    pull(p);
    return p;
  }
  // p 里一共有几个数。
  int total(int p) const { return tr[p].cnt; }
  // 返回 {最高出现次数, 达到该次数的那些数之和}。
  pair<int, int> mode(int p) const { return {tr[p].mx, sum[p]}; }
  // 往 p 里加 d 个 x，返回新的根。d 是负数就是删。
  int add(int p, int x, int d = 1) { return d ? add(p, x, d, 1, n) : p; }
  int add(int p, int x, int d, int L, int R)
  {
    if (!p || tr[p].key == x) return leaf(p, x, tr[p].cnt + d);
    int m = (L + R) / 2, a = tr[p].ls, b = tr[p].rs;
    // p 是存着别的数的叶子：让它当孩子，再给上面新开一个节点。
    if (tr[p].key)
    {
      if (tr[p].key <= m) a = p;
      else b = p;
      p = 0;
    }
    if (x <= m) a = add(a, x, d, L, m);
    else b = add(b, x, d, m + 1, R);
    return join(p, a, b);
  }
  // 把 p 和 q 合成一袋，返回新的根。
  int merge(int p, int q) { return merge(p, q, 1, n); }
  int merge(int p, int q, int L, int R)
  {
    // 有一边是空的，另一边整棵拿来用。
    if (!p || !q) return p + q;
    // 有一边是叶子，等于往另一边加几个相同的数。
    if (tr[p].key) swap(p, q);
    if (tr[q].key)
    {
      del(q);
      return add(p, tr[q].key, tr[q].cnt, L, R);
    }
    int m = (L + R) / 2;
    int a = merge(tr[p].ls, tr[q].ls, L, m);
    int b = merge(tr[p].rs, tr[q].rs, m + 1, R);
    // 结果写在 p 上，q 用完回收。
    del(q);
    return join(p, a, b);
  }
  // 取出 [l, r] 内的数，返回 {留下的树, 取出的树}。
  pair<int, int> split(int p, int l, int r) { return split(p, l, r, 1, n); }
  pair<int, int> split(int p, int l, int r, int L, int R)
  {
    // 叶子只有一个数，把范围缩到这个数。
    if (tr[p].key) L = R = tr[p].key;
    // 不相交就全留下，全包含就整棵取出。
    if (!p || r < L || R < l) return {p, 0};
    if (l <= L && R <= r) return {0, p};
    int m = (L + R) / 2, ls = tr[p].ls, rs = tr[p].rs;
    auto [a, c] = split(ls, l, r, L, m);
    auto [b, d] = split(rs, l, r, m + 1, R);
    // 留下的 a、b 仍接在 p 下面，取出的 c、d 接到新节点下面。
    p = join(p, a, b);
    return {p, join(0, c, d)};
  }
  // 返回出现次数最多的数。last 为 true 取最大的，否则取最小的。
  int mode_key(int p, bool last = true) const
  {
    while (p && !tr[p].key)
    {
      int a = tr[p].ls, b = tr[p].rs;
      // 两边最高次数相同时才看 last。
      if (tr[a].mx == tr[b].mx) p = last ? b : a;
      else p = tr[a].mx > tr[b].mx ? a : b;
    }
    return tr[p].key;
  }
  // 返回 [l, r] 内的 {总个数, 最高次数, 达到该次数的最小数}。
  array<int, 3> query(int p, int l, int r) const
  {
    // q 是最高次数所在的节点，次数相同时留靠左的。
    int cnt = 0, q = 0;
    auto go = [&](auto&& self, int p, int L, int R) -> void
    {
      if (tr[p].key) L = R = tr[p].key;
      if (!p || r < L || R < l) return;
      if (l <= L && R <= r)
      {
        cnt += tr[p].cnt;
        if (tr[p].mx > tr[q].mx) q = p;
        return;
      }
      int m = (L + R) / 2;
      self(self, tr[p].ls, L, m);
      self(self, tr[p].rs, m + 1, R);
    };
    go(go, p, 1, n);
    return {cnt, tr[q].mx, mode_key(q, false)};
  }
  // 按重数从小到大找第 k 个键，k 越界返回 0。
  int kth(int p, int k) const
  {
    if (k < 1 || k > total(p)) return 0;
    while (!tr[p].key)
    {
      int c = total(tr[p].ls);
      if (k <= c) p = tr[p].ls;
      else k -= c, p = tr[p].rs;
    }
    return tr[p].key;
  }
  // 从小到大访问每个数，调用 visit(数, 出现次数)。
  void for_each(int p, auto&& visit) const
  {
    if (!p) return;
    int x = tr[p].key;
    if (x) visit(x, tr[p].cnt);
    else
    {
      for_each(tr[p].ls, visit);
      for_each(tr[p].rs, visit);
    }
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

  int n;
  cin >> n;
  vector<int> color(n + 1), root(n + 1), ans(n + 1);
  for (int i = 1; i <= n; ++i) cin >> color[i];
  vector<vector<int>> g(n + 1);
  for (int i = 1; i < n; ++i)
  {
    int u, v;
    cin >> u >> v;
    g[u].push_back(v);
    g[v].push_back(u);
  }
  Hld h(g);
  FrequencyForest<> f(n);
  for (int i = n; i >= 1; --i)
  {
    int u = h.rev[i], p = h.parent[u];
    root[u] = f.add(root[u], color[u]);
    ans[u] = f.mode(root[u]).second;
    if (p) root[p] = f.merge(root[p], root[u]);
  }
  for (int i = 1; i <= n; ++i) cout << ans[i] << (i == n ? '\n' : ' ');
}
