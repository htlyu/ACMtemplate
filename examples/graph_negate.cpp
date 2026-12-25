// 读 n m k 和 m 条非负有向边，允许至多 k 次把一次过边费用取反。
// 输出 1 到 n 的最低费用，不可达输出 IMPOSSIBLE。
#include <bits/stdc++.h>
using namespace std;

#define int long long
using u64 = unsigned long long;
const int inf = 4e18;

// 对每个 j，把 a[j] 更新为 a[j] 和 x + b[j] 中较小的。inf 表示走不到。
inline void min_plus_row(vector<int>& a, const vector<int>& b, int x)
{
  if (x == inf) return;
  // 走不到时候选值取 inf，不会改小 a[j]。这里不用 if 跳过，
  // 因为每个 j 都做同样的事，编译器能一次算几个 j，实测快三成。
  for (int j = 1; j < ssize(b); ++j) a[j] = min(a[j], b[j] == inf ? inf : x + b[j]);
}

// 求有向图任意两点间的最短路。可以有负边，不能有负环。
inline vector<vector<int>> floyd(int n, const vector<array<int, 3>>& edges)
{
  // d[i][j] 是目前已知的从 i 到 j 的最短距离，inf 表示走不到。
  vector d(n + 1, vector<int>(n + 1, inf));
  for (int i = 1; i <= n; ++i) d[i][i] = 0;
  for (auto [u, v, w] : edges) d[u][v] = min(d[u][v], w);
  // 第 k 轮允许经过点 k，用它更新每个起点的一行。k 必须在最外层。
  for (int k = 1; k <= n; ++k)
    for (auto& row : d) min_plus_row(row, d[k], row[k]);
  return d;
}

// 返回 min(c, a 接 b)：先按 a 走一段，再按 b 走一段的最小费用。
inline vector<vector<int>> min_plus(const vector<vector<int>>& a,
                                    const vector<vector<int>>& b,
                                    vector<vector<int>> c = {})
{
  if (a.empty() || b.empty()) return {};
  // 没给 c 就全填无穷大，表示还没有任何方案。
  if (c.empty()) c.assign(a.size(), vector<int>(b.back().size(), inf));
  // k 是两段路的接头点。从 k 出发哪也去不了时，整个跳过。
  for (int k = 1; k < ssize(b); ++k)
    if (ranges::min(b[k]) != inf)
      for (int i = 1; i < ssize(a); ++i) min_plus_row(c[i], b[k], a[i][k]);
  return c;
}

// 有向图，最多 k 次把正要走的边权取反，求任意两点最小费用。
inline vector<vector<int>> discount_paths(int n, const vector<array<int, 3>>& edges,
                                          int k)
{
  // d 是当前次数上限下的答案，先算一次都不取反的情况。
  auto d = floyd(n, edges);
  // b[u][v] 是取反后走 u 到 v 这条边的费用，重边取最便宜的。
  vector b(n + 1, vector<int>(n + 1, inf));
  for (auto [u, v, w] : edges)
    if (w > 0) b[u][v] = min(b[u][v], -w);
  // 从高到低读 k 的二进制，每读一位，上限先翻倍，这位是 1 再加 1。
  for (int h = bit_width((u64)k) - 1; h >= 0; --h)
  {
    // limit 是读完这一位后的上限，e 是这个上限下的答案。
    // 偶数：两段 d 相接。奇数：中间夹一条取反边，或沿用原来的 d。
    int limit = k >> h;
    auto e = limit % 2 ? min_plus(d, min_plus(b, d), d) : min_plus(d, d);
    // 次数变多也没变便宜，以后也不会再变，提前结束。
    if (e == d) break;
    d = move(e);
    // 只在上限刚到 1 时筛边：有更便宜的走法，就不必取反它。
    if (limit == 1)
      for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
          if (d[i][j] != b[i][j]) b[i][j] = inf;
  }
  return d;
}

// 主程序
signed main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int n, m, k;
  cin >> n >> m >> k;
  vector<array<int, 3>> edges(m);
  for (auto& [u, v, w] : edges) cin >> u >> v >> w;
  int d = discount_paths(n, edges, k)[1][n];
  if (d == inf) cout << "IMPOSSIBLE\n";
  else cout << d << '\n';
}
