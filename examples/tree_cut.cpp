// 消耗战（洛谷 P2495）。读 n、带非负边权的树和询问数。
// 每次给 k 个关键点，输出切断它们与根 1 的最小总费用。
#include <bits/stdc++.h>
using namespace std;

#define int long long
const int inf = 4e18;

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

// 删边使根到不了任何关键点，求最小总费用。
inline int virtual_cut(const Hld& h, const vector<int>& cost, vector<int> keys)
{
  // 换成 DFS 序再排序，祖先排在后代前面。
  for (int& u : keys) u = h.in[u];
  ranges::sort(keys);
  // 根自己是关键点，断不开，返回 inf。
  if (!keys.empty() && keys[0] == 1) return inf;
  // stk 从底到顶是虚树上由根往下的一条链。
  // f[i] 是把 stk[i] 下面的关键点都断开的费用，关键点自己记 inf。
  vector<int> stk{h.root}, f{0};
  // 弹掉 v 下面的点，把费用交给父亲，最后 v 在栈顶。
  auto pop_to = [&](int v)
  {
    while (stk.back() != v)
    {
      // 换题改这里：在 u 上方断一条边，或者把 u 的各分支分别断开。
      int u = stk.back(), w = min(cost[u], f.back());
      stk.pop_back();
      f.pop_back();
      // v 比剩下的栈顶深，说明 v 是新的分叉点，入栈当父亲。
      if (h.depth[stk.back()] < h.depth[v])
      {
        stk.push_back(v);
        f.push_back(0);
      }
      // 换题改这里：孩子的费用怎样并进父亲。
      f.back() += w;
    }
  };
  for (int x : keys)
  {
    int u = h.rev[x];
    pop_to(h.lca(stk.back(), u));
    // 栈顶是关键点，断开它时 u 也断开了，跳过。
    if (f.back() == inf) continue;
    stk.push_back(u);
    f.push_back(inf);
  }
  pop_to(h.root);
  return f[0];
}

// 主程序
signed main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int n;
  cin >> n;
  vector<vector<int>> g(n + 1);
  vector<array<int, 3>> edges(n - 1);
  for (auto& [u, v, w] : edges)
  {
    cin >> u >> v >> w;
    g[u].push_back(v);
    g[v].push_back(u);
  }
  Hld h(g);
  vector<int> cost(n + 1, inf);
  for (auto [u, v, w] : edges) cost[h.parent[u] == v ? u : v] = w;
  for (int i = 2; i <= n; ++i)
  {
    int u = h.rev[i];
    cost[u] = min(cost[u], cost[h.parent[u]]);
  }
  int q;
  cin >> q;
  while (q--)
  {
    int k;
    cin >> k;
    vector<int> keys(k);
    for (int& u : keys) cin >> u;
    // 关键点里有根时断不开，输出 -1。
    int ans = virtual_cut(h, cost, keys);
    cout << (ans == inf ? -1 : ans) << '\n';
  }
}
