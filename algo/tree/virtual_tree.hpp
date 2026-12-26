#ifndef ACM_TREE_HLD
#define ACM_TREE_HLD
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
#endif

#ifndef ACM_TREE_VIRTUAL_TREE
#define ACM_TREE_VIRTUAL_TREE
// 虚树：只留关键点、它们的 LCA 和根，重新编号成一棵小树。
struct VirtualTree
{
  // node[i] 是局部编号 i 的原编号，parent[i] 是它父亲的局部编号。
  // id[j] 是 keys[j] 的局部编号，j 从 0 开始。
  vector<int> node{0}, parent{0}, id;
  VirtualTree(const Hld& h, const vector<int>& keys)
  {
    if (!h.n) return;
    // a 存虚树里各点的 DFS 序。根的 DFS 序是 1，先放进去。
    vector<int> a{1};
    a.reserve(2 * keys.size() + 2);
    for (int u : keys) a.push_back(h.in[u]);
    ranges::sort(a);
    // 相邻两个点的 LCA 就是所有需要补上的分叉点。
    for (int i = 1; i <= ssize(keys); ++i)
    {
      int u = h.rev[a[i - 1]], v = h.rev[a[i]];
      a.push_back(h.in[h.lca(u, v)]);
    }
    // 再排一次并去重，下标加一就是局部编号，祖先排在后代前面。
    ranges::sort(a);
    a.erase(unique(a.begin(), a.end()), a.end());
    node.reserve(a.size() + 1);
    parent.reserve(a.size() + 1);
    for (int x : a)
    {
      int u = h.rev[x], p = node.size() - 1;
      // 从前一个点沿父亲往上走，遇到的第一个祖先就是 u 的父亲。
      // 被跳过的点子树已走完，以后不会再碰到，所以总共很快。
      while (p && !h.is_ancestor(node[p], u)) p = parent[p];
      node.push_back(u);
      parent.push_back(p);
    }
    id.reserve(keys.size());
    for (int u : keys) id.push_back(ranges::lower_bound(a, h.in[u]) - a.begin() + 1);
  }
  // 原编号 u 的局部编号，不在虚树里返回 0。node 按 DFS 序可二分。
  int index(const Hld& h, int u) const
  {
    auto p = lower_bound(node.begin() + 1, node.end(), h.in[u],
                         [&](int v, int x) { return h.in[v] < x; });
    return p != node.end() && *p == u ? p - node.begin() : 0;
  }
};
#endif
