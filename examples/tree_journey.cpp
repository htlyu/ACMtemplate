// NOI 2018 归程。每组读连通图的长度和海拔，再按上次答案解码起点、水位。
// 车只能通过海拔严格高于水位的边，输出回到 1 的最短步行距离。
#include <bits/stdc++.h>
using namespace std;

#define int long long
const int inf = 4e18;

// 一条出边：终点、边权、原边编号（不需要就不填）。
struct WeightedArc
{
  int to, weight, id = 0;
};
// g[u] 存从 u 出发的所有边。
using WeightedGraph = vector<vector<WeightedArc>>;

// 求 s 到每个点的最短距离，边权不能为负。
// 也可传一基初始费用 d，inf 表示不是起点。s=0 表示只用 d。
inline vector<int> distances(const WeightedGraph& g, int s, vector<int> d = {})
{
  // 小根堆，存（距离，点号），最近的在堆顶。
  priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> q;
  if (d.empty()) d.assign(g.size(), inf);
  else
    for (int i = 1; i < ssize(g); ++i)
      if (d[i] != inf) q.emplace(d[i], i);
  // 若还指定了零费用起点 s，只在它能改善初值时入堆。
  if (g.size() > 1 && s && d[s] > 0)
  {
    d[s] = 0;
    q.emplace(0, s);
  }
  while (!q.empty())
  {
    auto [x, u] = q.top();
    q.pop();
    // u 后来找到过更短的路，这份是旧记录，扔掉。
    if (x != d[u]) continue;
    for (auto [v, w, id] : g[u])
      // 换题改这里：经过 u 到 v 更近，就更新并入堆。
      if (x + w < d[v])
      {
        d[v] = x + w;
        q.emplace(d[v], v);
      }
  }
  return d;
}

// Kruskal 重构树：把合并过程记成一棵树，查询瓶颈和连通块。
// 瓶颈指两点间各条路上的最大权值，最小能是多少。
struct KruskalTree
{
  // 重构树本身，编号用重链剖分（每个点和最大的孩子连成一条链）。
  struct Tree
  {
    // parent 是父亲，top 是所在重链最上面的点。
    // 子树占编号 in 到 out，rev 由编号查点。
    int n, root;
    vector<int> parent, in, out, rev, top;
    explicit Tree(int m) : parent(m), in(m), out(m), rev(m), top(m) {}
    // order 是除总根 r 以外的所有点，孩子排在父亲前面。
    // 总根的编号最大，所以总点数也是 r。
    void build(int r, const vector<int>& order)
    {
      n = root = r;
      // siz 是子树大小，son 是重儿子（子树最大的孩子）。
      vector<int> siz(n + 1, 1), son(n + 1), last(n + 1);
      siz[0] = 0;
      for (int u : order)
      {
        // 没有父亲的是各块的根，接到总根下。
        if (!parent[u]) parent[u] = root;
        int p = parent[u];
        siz[p] += siz[u];
        if (siz[u] > siz[son[p]]) son[p] = u;
      }
      in[root] = 1;
      top[root] = rev[1] = root;
      // last[p] 是 p 的编号段里还没分出去的最右位置。
      out[root] = last[root] = n;
      // 倒着走，父亲先编号。重儿子紧跟父亲，轻儿子从右端往左放。
      for (int u : order | views::reverse)
      {
        int p = parent[u];
        if (u == son[p])
        {
          top[u] = top[p];
          in[u] = in[p] + 1;
        }
        else
        {
          top[u] = u;
          last[p] -= siz[u];
          in[u] = last[p] + 1;
        }
        out[u] = last[u] = in[u] + siz[u] - 1;
        rev[in[u]] = u;
      }
    }
    bool is_ancestor(int u, int v) const { return in[u] <= in[v] && in[v] <= out[u]; }
    int lca(int u, int v) const
    {
      while (top[u] != top[v])
      {
        if (in[u] < in[v]) swap(u, v);
        u = parent[top[u]];
      }
      return in[u] < in[v] ? u : v;
    }
  };
  // n 是原图点数，vertex 表示用点权建树。
  int n;
  bool descending, vertex;
  // weight 是重构树各点的权值，边权版中原图的点记 0。
  // dsu 是并查集的上级，代表就是这一块在重构树里的根。
  // 所以合并时代表必须是新点，不能按大小合并。
  vector<int> weight, dsu;
  Tree h;
  int find(int u)
  {
    while (dsu[u] != u) u = dsu[u] = dsu[dsu[u]];
    return u;
  }
  // 边权版：按边权排序，每次真正合并都新建一个点 r 来记录。
  KruskalTree(int n, vector<array<int, 3>> edges, bool desc = false)
      : n(n), descending(desc), vertex(false), weight(2 * n + 2), dsu(2 * n + 2),
        h(2 * n + 2)
  {
    sort(edges.begin(), edges.end(),
         [&](auto& a, auto& b) { return desc ? a[2] > b[2] : a[2] < b[2]; });
    iota(dsu.begin(), dsu.end(), 0LL);
    int r = n;
    for (auto [u, v, w] : edges)
    {
      u = find(u), v = find(v);
      if (u == v) continue;
      weight[++r] = w;
      // 重构树里 r 是两块的父亲，并查集里 r 是合并后的代表。
      h.parent[u] = h.parent[v] = r;
      dsu[u] = dsu[v] = r;
    }
    // 新点编号总比孩子大，按编号排就是孩子在前。
    vector<int> order(r);
    iota(order.begin(), order.end(), 1LL);
    h.build(r + 1, order);
  }
  // 点权版：按点权逐个加入点，新点直接当合并后的根。
  KruskalTree(const vector<vector<int>>& g, const vector<int>& values, bool desc = false)
      : n(max<int>(0, ssize(values) - 1)), descending(desc), vertex(true), weight(values),
        dsu(n + 2), h(n + 2)
  {
    weight.resize(n + 2);
    vector<int> order(n);
    iota(order.begin(), order.end(), 1LL);
    sort(order.begin(), order.end(), [&](int a, int b)
         { return desc ? weight[a] > weight[b] : weight[a] < weight[b]; });
    for (int u : order)
    {
      dsu[u] = u;
      for (int v : g[u])
      {
        // dsu 为 0 的邻居还没加入，等它加入时再合并。
        if (!dsu[v]) continue;
        v = find(v);
        if (v != u) h.parent[v] = dsu[v] = u;
      }
    }
    h.build(n + 1, order);
  }
  int lca(int u, int v) const
  {
    int p = h.lca(u, v);
    return p == h.root ? 0 : p;
  }
  // 换题改这里：重构树上的点 x 是否满足阈值。
  bool ok(int x, int limit, bool strict) const
  {
    // 总根是为连成一棵树额外加的，0 是它的父亲，都不能走到。
    if (!x || x == h.root) return false;
    // 边权版中原图的点没有权值，总能停留。
    if (!vertex && x <= n) return true;
    if (weight[x] == limit) return !strict;
    return descending ? weight[x] > limit : weight[x] < limit;
  }
  // 从 u 出发只走满足阈值的边或点，返回所在连通块的重构根。
  int component(int u, int limit, bool strict = false) const
  {
    if (!ok(u, limit, strict)) return 0;
    // 越往上越难满足。链顶的父亲满足，就整条链跳过去。
    while (ok(h.parent[h.top[u]], limit, strict)) u = h.parent[h.top[u]];
    // 答案在 u 到链顶之间，同一条链编号连续，二分最高的点。
    int l = h.in[h.top[u]], r = h.in[u];
    while (l < r)
    {
      int mid = (l + r) / 2;
      if (ok(h.rev[mid], limit, strict)) r = mid;
      else l = mid + 1;
    }
    return h.rev[l];
  }
};

// 主程序
void solve()
{
  int n, m;
  cin >> n >> m;
  WeightedGraph g(n + 1);
  vector<array<int, 3>> edges;
  for (int i = 1; i <= m; ++i)
  {
    int u, v, length, height;
    cin >> u >> v >> length >> height;
    g[u].push_back({v, length, i});
    g[v].push_back({u, length, i});
    edges.push_back({u, v, height});
  }
  auto best = distances(g, 1);
  KruskalTree t(n, move(edges), true);
  best.resize(t.h.n + 1, inf);
  for (int i = t.h.n; i > 1; --i)
  {
    int u = t.h.rev[i], p = t.h.parent[u];
    best[p] = min(best[p], best[u]);
  }
  int q, k, s, last = 0;
  cin >> q >> k >> s;
  while (q--)
  {
    int v, p;
    cin >> v >> p;
    v = (v + k * last - 1) % n + 1;
    p = (p + k * last) % (s + 1);
    last = best[t.component(v, p, true)];
    cout << last << '\n';
  }
}

signed main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int t;
  cin >> t;
  while (t--) solve();
}
