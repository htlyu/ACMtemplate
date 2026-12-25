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
#endif

#ifndef ACM_TREE_SUBTREE_MODES
#define ACM_TREE_SUBTREE_MODES
// 对每个点，求子树里出现次数最多的颜色编号之和。树上启发式合并。
inline vector<int> subtree_modes(const Hld& h, const vector<int>& color)
{
  int n = h.n;
  // 离散化：val 是排好序的不同颜色，用排名代替颜色当数组下标。
  vector<int> val(color.begin() + 1, color.end());
  sort(val.begin(), val.end());
  val.erase(unique(val.begin(), val.end()), val.end());
  // c[i] 是 DFS 序第 i 个点的颜色排名，cnt[x] 是颜色 x 的次数。
  vector<int> c(n + 1), cnt(val.size()), ans(n + 1);
  for (int i = 1; i <= n; ++i)
    c[i] = lower_bound(val.begin(), val.end(), color[h.rev[i]]) - val.begin();
  // best 是目前最大的次数，sum 是达到它的颜色编号之和。
  int best = 0, sum = 0;
  // 换题改这里：加入 DFS 序第 i 个点时，怎么更新统计结果。
  auto add = [&](int i)
  {
    int x = c[i];
    ++cnt[x];
    if (cnt[x] > best) best = cnt[x], sum = 0;
    if (cnt[x] == best) sum += val[x];
  };
  // 按 DFS 序倒着走，轮到 u 时，只留着重儿子子树的统计结果。
  for (int i = n; i; --i)
  {
    int u = h.rev[i];
    // 加入 u 自己，再跳过重儿子的子树，逐点加入其余孩子的子树。
    add(i);
    for (int j = i + h.size[h.heavy[u]] + 1; j <= h.out[u]; ++j) add(j);
    ans[u] = sum;
    // u 是链顶，说明它不是重儿子，结果不能留给父亲，全部清空。
    // 换题时新增的统计量也在这里归零。
    if (u == h.top[u])
    {
      for (int j = i; j <= h.out[u]; ++j) cnt[c[j]] = 0;
      best = sum = 0;
    }
  }
  return ans;
}
#endif
