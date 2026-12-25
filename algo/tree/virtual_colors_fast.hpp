#ifndef ACM_TREE_HLD_FAST
#define ACM_TREE_HLD_FAST
namespace fast
{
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
    // 一层层往下找点，rev 暂存访问顺序，保证父亲排在孩子前面。
    int m = 1;
    rev[1] = root;
    for (int i = 1; i <= m; ++i)
    {
      int u = rev[i];
      for (int v : g[u])
        if (v != parent[u])
        {
          parent[v] = u;
          depth[v] = depth[u] + 1;
          rev[++m] = v;
        }
    }
    // 倒着走时孩子都已算完，累加子树大小，顺便选出重儿子。
    for (int i = n; i > 1; --i)
    {
      int u = rev[i], p = parent[u];
      size[p] += size[u];
      if (size[u] > size[heavy[p]]) heavy[p] = u;
    }
    // 给每棵子树分一整段编号。重儿子紧跟父亲，同链编号才连续。
    // 其他孩子从父亲那段的右端拿，out[p] 暂存还没分掉的右端。
    out[0] = n;
    for (int i = 1; i <= n; ++i)
    {
      int u = rev[i], p = parent[u];
      bool light = heavy[p] != u;
      if (light) out[p] -= size[u];
      top[u] = light ? u : top[p];
      in[u] = (light ? out[p] : in[p]) + 1;
      out[u] = in[u] + size[u] - 1;
    }
    // 编号分完，rev 改存最终含义，并恢复被借用的 out。
    for (int u = 1; u <= n; ++u)
    {
      rev[in[u]] = u;
      out[u] = in[u] + size[u] - 1;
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
    // 答案在当前链上。这段从上到下是先不满足、后满足，用二分。
    return *partition_point(rev.begin() + in[top[u]], rev.begin() + in[u],
                            [&](int x) { return !ok(x); });
  }
  // 把 u 到 v 的路径拆成几段编号区间，逐段调用 f，返回 LCA。
  // 边权存在较深端点上时，让 edges 为 true。
  int path(int u, int v, auto f, bool edges = false) const
  {
    while (true)
    {
      // 让 v 是编号较大的一端，不同链时总是跳 v。
      if (in[u] > in[v]) swap(u, v);
      if (top[u] == top[v]) break;
      f(in[top[v]], in[v]);
      v = parent[top[v]];
    }
    // 已在同一条链上，u 就是 LCA。边权模式从 u 的下一个点开始。
    if (in[u] + edges <= in[v]) f(in[u] + edges, in[v]);
    return u;
  }
  int lca(int u, int v) const
  {
    return path(u, v, [](int, int) {});
  }
};
} // namespace fast
#endif

#ifndef ACM_TREE_VIRTUAL_TREE_FAST
#define ACM_TREE_VIRTUAL_TREE_FAST
namespace fast
{
// 虚树：只留关键点、它们的 LCA 和根，重新编号成一棵小树。
struct VirtualTree
{
  // node[i] 是局部编号 i 的原编号，parent[i] 是它父亲的局部编号。
  // id[j] 是 keys[j] 的局部编号，j 从 0 开始。
  vector<int> node{0}, parent{0}, id;
  VirtualTree(const Hld& h, const vector<int>& keys) : id(keys.size())
  {
    if (!h.n) return;
    // 每项是（DFS 序，在 keys 里的下标）。多放一个根，下标记 -1。
    vector<pair<int, int>> a(keys.size() + 1);
    a.back() = {1, -1};
    for (int i = 0; i < ssize(keys); ++i) a[i] = {h.in[keys[i]], i};
    // DFS 序从大到小，后代总排在祖先前面。
    ranges::sort(a, greater{}, &pair<int, int>::first);
    node.reserve(2 * a.size());
    parent.reserve(2 * a.size());
    // 先借 parent 当栈，从栈底到栈顶是一条由根往下的链。
    parent.push_back(h.root);
    for (auto [x, i] : a)
    {
      int u = h.rev[x], v = h.lca(parent.back(), u);
      // v 是两点的 LCA。比 v 深的点不会再有新后代，弹出存好。
      while (h.in[parent.back()] > h.in[v])
      {
        node.push_back(parent.back());
        parent.pop_back();
      }
      if (parent.back() != v) parent.push_back(v);
      if (u != v) parent.push_back(u);
      // u 在栈顶，下次最先弹出，所以会放在 node 的这个位置。
      if (i >= 0) id[i] = node.size();
    }
    // 最后处理的是根，所以栈里只剩它。
    node.push_back(h.root);
    // 弹出时 DFS 序从大到小，反转后父亲就排在孩子前面。
    reverse(node.begin() + 1, node.end());
    parent[1] = 0;
    for (int i = 2; i < ssize(node); ++i)
    {
      // 从前一个点沿父亲往上走，第一个祖先就是 i 的父亲。
      int p = i - 1;
      while (!h.is_ancestor(node[p], node[i])) p = parent[p];
      parent.push_back(p);
    }
    // node 反转过，位置也要换算。
    for (int& i : id) i = node.size() - i;
  }
  // 原编号 u 的局部编号，不在虚树里返回 0。node 按 DFS 序可二分。
  int index(const Hld& h, int u) const
  {
    auto p = lower_bound(node.begin() + 1, node.end(), h.in[u],
                         [&](int v, int x) { return h.in[v] < x; });
    return p != node.end() && *p == u ? p - node.begin() : 0;
  }
};
} // namespace fast
#endif

#ifndef ACM_TREE_VIRTUAL_COLORS_FAST
#define ACM_TREE_VIRTUAL_COLORS_FAST
namespace fast
{
// 多个颜色轮流扩张，求每个目标点最后的颜色。
inline vector<int> virtual_colors(const Hld& h, const vector<array<int, 2>>& starts,
                                  const vector<int>& targets)
{
  // 目标在前、起点在后，一起建虚树。
  vector<int> keys;
  keys.reserve(targets.size() + starts.size());
  keys.insert(keys.end(), targets.begin(), targets.end());
  for (auto [u, w] : starts) keys.push_back(u);
  VirtualTree t(h, keys);
  int n = t.node.size();
  // 依次是占领轮次、颜色、到起点的距离。比大小时先轮次后颜色。
  using State = array<int, 3>;
  vector<State> a(n, {inf, 0, 0});
  // 起点在第 0 轮就已占好。
  for (int i = 0; i < ssize(starts); ++i) a[t.id[targets.size() + i]] = {0, i + 1, 0};
  // 原编号用不到了，改存深度，方便算距离。
  for (int& u : t.node) u = h.depth[u];
  // 让占领 u 的颜色试着去占 v。
  auto send = [&](int u, int v)
  {
    auto [r, c, d] = a[u];
    // u 没颜色、v 已是同色、v 是起点，都不用动。
    if (!c || a[v][1] == c || !a[v][0]) return;
    d += abs(t.node[u] - t.node[v]);
    // 轮次是总距离除以速度，向上取整。
    a[v] = min(a[v], State{(d - 1) / starts[c - 1][1] + 1, c, d});
  };
  // 先从下往上收集子树里的颜色，再从上往下补父亲那边的。
  for (int i = n - 1; i > 1; --i) send(i, t.parent[i]);
  for (int i = 2; i < n; ++i) send(t.parent[i], i);
  // 只留目标点的部分，换成颜色返回。
  t.id.resize(targets.size());
  for (int& i : t.id) i = a[i][1];
  return move(t.id);
}
} // namespace fast
#endif
