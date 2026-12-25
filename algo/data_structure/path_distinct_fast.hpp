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

#ifndef ACM_DATA_STRUCTURE_MO_ORDER_FAST
#define ACM_DATA_STRUCTURE_MO_ORDER_FAST
namespace fast
{
// 给莫队的询问排处理顺序，不用比较排序。
// 返回块长、每块的第一问 head、每问的下一问 next，-1 为没有。
inline auto mo_order(int n, int m, auto key, bool roll = false)
{
  // 左端每 b 个位置一块。右端每 2 的 h 次方个一桶，回滚时一个一桶。
  int b = n / sqrt(m + 1) + 1, h = roll ? 0 : bit_width((u64)n / (m + 1));
  // end[j] 是第 j 桶的第一问，next 先用来串同一桶的询问。
  vector<int> end((n >> h) + 1, -1), head(n / b + 1, -1), next(m);
  for (int i = 0; i < m; ++i)
  {
    auto [x, y] = key(i);
    // 先按右端装桶。奇数块把右端翻转，相邻两块就能一去一回。
    int j = !roll && x / b % 2 ? n - y : y;
    next[i] = exchange(end[j >> h], i);
  }
  // 再从大桶到小桶取出，插到所属左块的最前面，小桶就排在前。
  for (int i : views::reverse(end))
    while (i >= 0)
    {
      // j 是同一桶的下一问。next[i] 从现在起改记同一块的下一问。
      int j = next[i], k = key(i).first / b;
      next[i] = exchange(head[k], i);
      i = j;
    }
  return tuple{b, move(head), move(next)};
}
} // namespace fast
#endif

#ifndef ACM_DATA_STRUCTURE_TREE_MO_FAST
#define ACM_DATA_STRUCTURE_TREE_MO_FAST
namespace fast
{
// 树上莫队：把路径询问重新排序，靠移动两个端点逐个回答。
inline vector<int> tree_mo(const Hld& h, vector<pair<int, int>> q, auto toggle, auto get)
{
  if (q.empty()) return {};
  // 走一遍树，每进入或离开一个点计一步。entry 是进入 u 的时刻，
  // 与真实步数只差一个常数。
  auto entry = [&](int u) { return 2 * h.in[u] - h.depth[u]; };
  // 编号最大的点最晚进入，它的 entry 就是最大值。
  // 按两端的 entry 分桶排序。ans 先存链表的下一个询问，后存答案。
  auto [b, head, ans] = mo_order(entry(h.rev[h.n]), ssize(q),
                                 [&](int i)
                                 {
                                   auto& [u, v] = q[i];
                                   if (h.in[u] > h.in[v]) swap(u, v);
                                   return pair{entry(u), entry(v)};
                                 });
  // 一个端点从 u 走到 v，另一个端点 w 不动。
  auto walk = [&](int u, int v, int w)
  {
    while (u != v)
    {
      // 让 u 是较晚进入的点，它一定可以往父亲走一步。
      if (h.in[u] < h.in[v]) swap(u, v);
      int p = h.parent[u];
      // w 在 u 的子树内时，路径上变化的是父亲 p，否则是 u。
      toggle(h.is_ancestor(u, w) ? p : u);
      u = p;
    }
  };
  // x 和 y 是当前路径的两端，开始时路径只有根一个点。
  int x = h.root, y = x;
  toggle(x);
  for (int i : head)
    while (i >= 0)
    {
      auto [u, v] = q[i];
      walk(x, u, y);
      walk(y, v, u);
      x = u;
      y = v;
      // 取出下一个询问的编号，同一格换成本次答案。
      i = exchange(ans[i], get());
    }
  return ans;
}
} // namespace fast
#endif

#ifndef ACM_DATA_STRUCTURE_RANKS
#define ACM_DATA_STRUCTURE_RANKS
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
#endif

#ifndef ACM_DATA_STRUCTURE_PATH_DISTINCT_FAST
#define ACM_DATA_STRUCTURE_PATH_DISTINCT_FAST
namespace fast
{
// 每条树上路径有多少种不同的颜色。
inline vector<int> path_distinct(const Hld& h, const vector<int>& color,
                                 const vector<pair<int, int>>& q)
{
  // id[u] 是颜色编号，从 1 起，变负表示 u 已在路径上。
  // cnt 借用离散化得到的数组，清零后存每种颜色出现几次。
  auto [cnt, id] = Ranks(color);
  ranges::fill(cnt, 0);
  int total = 0;
  auto toggle = [&](int u)
  {
    int& x = id[u];
    // 次数从 0 变 1 时多一种颜色，从 1 变 0 时少一种。
    if (x > 0) total += cnt[x]++ == 0;
    else total -= --cnt[-x] == 0;
    x = -x;
  };
  return tree_mo(h, q, toggle, [&] { return total; });
}
} // namespace fast
#endif
