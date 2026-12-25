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

#ifndef ACM_TREE_SUBTREE_MODES_FAST
#define ACM_TREE_SUBTREE_MODES_FAST
namespace fast
{
// 对每个点，求子树里出现次数最多的颜色编号之和。
inline vector<int> subtree_modes(const Hld& h, const vector<int>& color)
{
  // id[u] 是与 u 同色的一个代表点，颜色能直接当下标时不用它。
  // freq 是各颜色的次数，建 id 时先借来存冲突的点。
  vector<int> id, freq(h.n + 1), ans(h.n + 1);
  // 颜色有负数或大于 n，不能当数组下标，先换成代表点的编号。
  if (ranges::any_of(color, [&](int x) { return x < 0 || x > h.n; }))
  {
    id.resize(h.n + 1);
    // 按余数分桶，借 ans 存每个桶里第一个出现的点。
    // mod 是不超过 n 的奇数，所以桶号在 1 到 n 之间。
    // 转成 u64 再取模，负数的余数才不会是负的。m 是冲突的点数。
    int m = 0, mod = (h.n - 1) | 1;
    for (int u = 1; u <= h.n; ++u)
    {
      auto& p = ans[1 + (u64)color[u] % mod];
      // 与桶里的点同色就共用它，否则算冲突，放进 freq。
      if (!p) p = u;
      if (color[p] == color[u]) id[u] = p;
      else freq[m++] = u;
    }
    auto rest = freq | views::take(m);
    // 冲突的点按颜色排序，同色的挨在一起，取第一个当代表。
    ranges::sort(rest, {}, [&](int u) { return color[u]; });
    int p = 0;
    for (int u : rest)
    {
      if (color[p] != color[u]) p = u;
      id[u] = p;
    }
  }
  // a[u] 是点 u 的颜色在 freq 里的下标。
  const auto& a = id.empty() ? color : id;
  // 次数从 base 开始算，不超过 base 的旧值都当作 0 次。
  // freq 里可能残留点号，它们都不超过 n，所以 base 从 n 开始。
  // best 是目前最大的计数（含 base），sum 是达到它的颜色编号之和。
  int base = h.n, best = base, sum = 0;
  auto add = [&](int u)
  {
    int& f = freq[a[u]];
    f = max(f, base) + 1;
    if (f > best) best = f, sum = 0;
    if (f == best) sum += color[u];
  };
  // 按 DFS 序倒着走，处理 u 时，重儿子的统计结果正好还在。
  for (int i = h.n; i; --i)
  {
    int u = h.rev[i];
    add(u);
    // 跳过重儿子的子树，只把其余孩子的子树逐点加进来。
    for (int j = i + h.size[h.heavy[u]] + 1; j <= h.out[u]; ++j) add(h.rev[j]);
    ans[u] = sum;
    // 重链走完了。抬高 base，旧次数全部作废，不用逐个清零。
    if (u == h.top[u]) base = best;
  }
  return ans;
}
} // namespace fast
#endif
