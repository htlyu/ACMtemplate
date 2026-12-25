// 树上数颜色。读 n、q、点颜色、n-1 条无向边和 q 对端点，输出路径上不同颜色数。
#include <bits/stdc++.h>
using namespace std;

#define int long long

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

// 树上莫队：把路径变成欧拉序上的一段区间，再做普通莫队。
inline vector<int> tree_mo(const Hld& h, const vector<pair<int, int>>& q, auto toggle,
                           auto get)
{
  int n = h.n, m = q.size();
  // 欧拉序：DFS 时进入、离开一个点各记一次，共 2n 个位置。
  // st、ed 是进入和离开 u 的位置，seq 由位置查点。
  vector<int> st(n + 1), ed(n + 1), seq(2 * n + 1);
  for (int u = 1; u <= n; ++u)
  {
    // 进入 u 之前进过 in-1 个点，其中除了 depth 个祖先都已离开。
    // 进和出的次数相加，再加一，就是 u 第一次出现的位置。
    st[u] = 2 * h.in[u] - h.depth[u] - 1;
    ed[u] = st[u] + 2 * h.size[u] - 1;
    seq[st[u]] = seq[ed[u]] = u;
  }
  // 一个询问：欧拉序上的左端、右端、要补上的 LCA、询问号。
  struct Query
  {
    int l, r, lca, id;
  };
  // p 是改写成区间以后的询问。
  vector<Query> p;
  p.reserve(m);
  for (int i = 0; i < m; ++i)
  {
    auto [u, v] = q[i];
    if (st[u] > st[v]) swap(u, v);
    int w = h.lca(u, v);
    // u 是祖先时取两次进入之间，否则从离开 u 开始，这时缺 LCA。
    if (w == u) p.push_back({st[u], st[v], 0, i});
    else p.push_back({ed[u], st[v], w, i});
  }
  // 普通莫队的排序：先比左端的块，奇数块右端从大到小。
  int b = 2 * n / sqrt(m + 1) + 1;
  auto key = [&](const Query& x)
  {
    int k = x.l / b;
    return pair{k, k % 2 ? -x.r : x.r};
  };
  ranges::sort(p, {}, key);
  vector<int> ans(m);
  // 加入和删除都是翻转一次。不在路径上的点出现两次，正好抵消。
  int l = 1, r = 0;
  for (auto [x, y, w, id] : p)
  {
    while (l > x) toggle(seq[--l]);
    while (r < y) toggle(seq[++r]);
    while (l < x) toggle(seq[l++]);
    while (r > y) toggle(seq[r--]);
    // 临时补上 LCA，取完答案再去掉。
    if (w) toggle(w);
    ans[id] = get();
    if (w) toggle(w);
  }
  return ans;
}

// 离散化：把很大的数换成 1, 2, 3, … 的名次，保持大小关系。
struct Ranks
{
  // value[k] 是第 k 小的不同值，id[i] 是 a[i] 的名次。
  vector<int> value, id;
  Ranks(const vector<int>& a) : value(a), id(a.size())
  {
    // p 是下标 1 到 n，按 a 的值从小到大排好。第 0 项占位，跳过。
    vector<int> order(a.size());
    iota(order.begin(), order.end(), 0LL);
    auto p = order | views::drop(1);
    ranges::sort(p, {}, [&](int i) { return a[i]; });
    // 从小到大扫，遇到新值名次加一。m 是当前名次。
    int m = 0;
    for (int i : p)
    {
      if (!m || value[m] != a[i]) value[++m] = a[i];
      id[i] = m;
    }
    // 只留下第 0 项和 m 个不同的值。
    value.resize(m + !a.empty());
  }
  int size() const { return ssize(value) - !value.empty(); }
};

// 每条树上路径有多少种不同的颜色。
inline vector<int> path_distinct(const Hld& h, const vector<int>& color,
                                 const vector<pair<int, int>>& q)
{
  // id[u] 是 u 的颜色换成的小编号，从 1 起，不超过点数。
  vector<int> id = Ranks(color).id;
  // on[u] 为 1 表示点 u 现在选中。取答案时，选中的正好是整条路径。
  // cnt[c] 是选中的点里颜色 c 有几个，total 是选中的颜色种数。
  vector<int> cnt(h.n + 1);
  vector<char> on(h.n + 1);
  int total = 0;
  // 换题改这里：加入、删除一个颜色为 c 的点，答案怎么变。
  auto add = [&](int c) { total += cnt[c]++ == 0; };
  auto del = [&](int c) { total -= --cnt[c] == 0; };
  // 树上莫队每次翻转一个点：now 是翻转后的状态，选中就加入，否则删掉。
  auto toggle = [&](int u)
  {
    bool now = !on[u];
    on[u] = now;
    if (now) add(id[u]);
    else del(id[u]);
  };
  return tree_mo(h, q, toggle, [&] { return total; });
}

// 主程序
signed main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  int n, q;
  cin >> n >> q;
  vector<int> color(n + 1);
  for (int i = 1; i <= n; ++i) cin >> color[i];
  vector<vector<int>> g(n + 1);
  for (int i = 1; i < n; ++i)
  {
    int u, v;
    cin >> u >> v;
    g[u].push_back(v);
    g[v].push_back(u);
  }
  vector<pair<int, int>> queries(q);
  for (auto& [x, y] : queries) cin >> x >> y;
  for (int value : path_distinct(Hld(g), color, queries)) cout << value << '\n';
}
