// 输入 n,m 和 m 条无向带权边 u v w，输出生成树最大边权与最小边权之差的最小值。
// 无生成树时输出 -1。
#include <bits/stdc++.h>
using namespace std;

#define int long long
const int inf = 4e18;

// 并查集：合并两组，查询是否同组。
struct Dsu
{
  // p[x] 为负：x 是组的代表，-p[x] 是组的大小。
  // p[x] 为正：p[x] 是 x 的上级。
  vector<int> p;
  explicit Dsu(int n) : p(n + 1, -1) {}

  // 往上找代表，并把沿途的点直接挂到代表名下。
  int find(int x) { return p[x] < 0 ? x : p[x] = find(p[x]); }
  int size(int x) { return -p[find(x)]; }
  bool same(int u, int v) { return find(u) == find(v); }
  bool unite(int u, int v)
  {
    u = find(u);
    v = find(v);
    if (u == v) return false;
    // 存的是负数，值更大说明组更小。让 u 是较大的组。
    if (p[u] > p[v]) swap(u, v);
    p[u] += p[v];
    p[v] = u;
    return true;
  }
};

// 求生成树中最大边权减最小边权的最小值，不连通返回空。
inline optional<int> minimum_spanning_width(int n, vector<array<int, 3>> e)
{
  if (n <= 1) return 0;
  if (n > ssize(e) + 1) return {};
  // 每个点都至少要用一条非自环边。
  // 所以选用的最小边权不超过 L，最大边权不低于 R。
  int L = inf, R = -inf;
  // around[v] 是 v 所连边的最小权和最大权，挨着放更快。
  vector<array<int, 2>> around(n + 1, {inf, -inf});
  for (auto [x, y, w] : e)
    if (x != y)
      for (int v : {x, y})
      {
        auto& [low, high] = around[v];
        low = min(low, w);
        high = max(high, w);
      }
  for (int i = 1; i <= n; ++i) L = min(L, around[i][1]), R = max(R, around[i][0]);
  Dsu f(n);
  // inf 表示还没找到生成树。
  int ans = inf;
  // 只把用过的点恢复成单独一组，不必每次重建并查集。
  auto clear = [&](auto a)
  {
    // 最外层会就地改写 e，端点可能已丢。此时边数够多，直接全清。
    // return void(...) 是先做括号里的事，再返回。
    if (ssize(a) + 1 >= n) return void(ranges::fill(f.p, -1));
    for (auto [x, y, w] : a) f.p[x] = f.p[y] = -1;
  };
  // g 是候选边，还要合并 k 次才连通。
  // 所选权值范围的左端不能超过 l，右端不能低于 r。
  auto solve = [&](auto&& self, span<array<int, 3>> g, int l, int r, int k,
                   bool root = false) -> void
  {
    if (r - l >= ans || !ans) return;
    // 两头的边只要用上，极差就不会比 ans 小，去掉。
    while (ssize(g) >= k && r - g.front()[2] >= ans) g = g.subspan(1);
    while (ssize(g) >= k && g.back()[2] - l >= ans) g = g.first(g.size() - 1);
    // l 不超过 r 时，可行范围都包含 l 到 r，权在其中的边先合并。
    // 其余边的端点换成所在组的代表，去掉变成自环的边。
    vector<array<int, 3>> t;
    if (l <= r)
    {
      for (auto [x, y, w] : g)
        if (l <= w && w <= r && f.unite(x, y) && !--k) break;
      auto v = g;
      int h = 0;
      if (k)
      {
        if (!root) t.resize(g.size()), v = t;
        for (auto [x, y, w] : g)
        {
          if (l <= w && w <= r) continue;
          x = f.find(x), y = f.find(y);
          if (x != y) v[h++] = {x, y, w};
        }
      }
      clear(g);
      if (!k) return void(ans = r - l);
      g = v.first(h);
    }
    int m = ssize(g);
    if (m < k) return;
    auto key = [](auto& a) { return a[2]; };
    // 用第 a 到 b 条边，并满足 l、r 的要求时，范围有多宽。
    auto cost = [&](int a, int b) { return max(r, g[b][2]) - min(l, g[a][2]); };
    // p 是固定的一端。d 为 1 固定左端向右扫，为 0 则相反。
    int p = 0, d = 1;
    // 最外层先排序，从最窄的连续 k 条边开始试。
    // 若 k 为 1，选一条边就够，直接取最小。
    if (root || k == 1)
    {
      if (k > 1 && !ranges::is_sorted(g, {}, key)) ranges::sort(g, {}, key);
      int best = cost(0, k - 1);
      for (int i = 1; i + k <= m; i++)
        if (int x = cost(i, i + k - 1); x < best) best = x, p = i;
      if (k == 1) return void(ans = min(ans, best));
    }
    else
    {
      // 看哪一端的候选更多，就在那一侧的四分之一处切。
      d = g[(m - 1) / 2][2] < l;
      p = d ? m / 4 : m - 1 - m / 4;
    }
    // 逐条加边，直到刚好合并够 k 次。
    int q = p, z = k;
    for (; q >= 0 && q < m; q += d ? 1 : -1)
      if (f.unite(g[q][0], g[q][1]) && !--z) break;
    int a = d ? p : q, b = d ? q : p;
    clear(g);
    if (!z) ans = min(ans, cost(a, b));
    // 已达到连续 k 条边给出的下界，不可能更好。
    if (root && ans == cost(a, a + k - 1)) return;
    // 更好的范围只会整体偏左或整体偏右，分别递归。
    // 扫描失败时 b=m 或 a=-1，对应的一支不用去。
    if (a >= d) self(self, g.first(b), min(l, g[a][2]), r, k);
    if (b < m - !d) self(self, g.subspan(a + 1), l, max(r, g[b][2]), k);
  };
  solve(solve, e, L, R, n - 1, true);
  return ans == inf ? nullopt : optional{ans};
}

// 主程序
signed main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int n, m;
  cin >> n >> m;
  vector<array<int, 3>> edges(m);
  for (auto& [u, v, w] : edges) cin >> u >> v >> w;
  auto ans = minimum_spanning_width(n, move(edges));
  cout << ans.value_or(-1) << '\n';
}
