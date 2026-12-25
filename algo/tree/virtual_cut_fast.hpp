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

#ifndef ACM_TREE_VIRTUAL_CUT_FAST
#define ACM_TREE_VIRTUAL_CUT_FAST
namespace fast
{
// 删边使根到不了任何关键点，求最小总费用。
inline int virtual_cut(const Hld& h, const vector<int>& cost, vector<int> keys)
{
  if (keys.empty()) return 0;
  // 换成 DFS 序再排序，祖先排在后代前面。
  for (int& u : keys) u = h.in[u];
  ranges::sort(keys);
  // last 是上一个保留下来的关键点。
  int last = h.rev[keys.front()];
  // 根自己是关键点，断不开，返回 inf。
  if (last == h.root) return inf;
  // 栈里存分叉点：根到它的最小边权，它下面已算完的费用。
  vector<pair<int, int>> st;
  int ans = 0;
  for (int i = 1; i <= ssize(keys); ++i)
  {
    // 最后多放一个根，让栈里剩下的都结算掉。
    int u = i == ssize(keys) ? h.root : h.rev[keys[i]];
    // 上面的关键点断开了，下面的自然也断开，跳过。
    if (h.is_ancestor(last, u)) continue;
    // v 是 last 和 u 的分叉处，结算 v 以下的左边部分。
    int v = h.lca(last, u);
    int sum = cost[last];
    // v 是根，或栈顶的 first 不超过 cost[v]，就合并结算栈顶。
    while (!st.empty() && (v == h.root || st.back().first <= cost[v]))
    {
      auto [cap, w] = st.back();
      st.pop_back();
      // 要么在它上方断一条边，要么把各分支分别断开，取便宜的。
      sum = min(cap, w + sum);
    }
    // 根的上方没有边可断，各分支的费用直接相加。
    if (v == h.root) ans += sum;
    else st.emplace_back(cost[v], sum);
    last = u;
  }
  return ans;
}
} // namespace fast
#endif
