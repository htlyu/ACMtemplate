// 输入 n、颜色数组（值域 1..n）及树的 n-1 条边。
// 逐行输出每种颜色至少出现一次的无向简单路径数，包含单点路径。
#include <bits/stdc++.h>
using namespace std;

#define int long long

// 对每种颜色，数树上有多少条路径至少经过它一次。
vector<int> color_path_counts(const vector<int>& color,
                              const vector<array<int, 2>>& edges)
{
  int n = max<int>(0, ssize(color) - 1);
  // 一条边拆成两个方向，编号是 i 和 i ^ 1，从 2 开始编。
  // first[u] 是从 u 出发的第一条边，next[i] 是同起点的下一条边。
  // 同起点的边首尾相接连成一圈，最后一条的下一条是第一条。
  vector<int> first(n + 1), next(2 * n);
  int m = 2;
  for (auto [x, y] : edges)
    for (int u : {x, y})
    {
      int& f = first[u];
      if (!f) f = next[m] = m;
      else next[m] = exchange(next[f], m);
      ++m;
    }

  // left[c] 是对颜色 c 还没结算的点数，inside 是还没离开的点数。
  // 结算一批点：算出它们和其余未结算点的路径数，再把它们去掉。
  vector<int> left(n + 1, n), ans(n + 1);
  // 以 n 为根深搜，不用递归。每条边去一次、回一次，共走 2(n-1) 步。
  // 每步走一条边 i，从 x 到 y，再从 y 的下一条边接着走。
  int inside = n, i = first[n];
  for (int step = 0; step < 2 * (n - 1); ++step)
  {
    auto [x, y] = edges[i / 2 - 1];
    if (i & 1) swap(x, y);
    int c = color[x], back = i ^ 1, go = next[back];
    if (next[i] > 0)
    {
      // 走向孩子 y。算出已离开、但对颜色 c 还没结算的点数。
      // 边 back 的 next 已用完，借来存它的相反数，回来时要用。
      next[back] = inside - left[c];
    }
    else
    {
      // next[i] 不为正，说明是从孩子 x 回到父亲 y。
      // 先结算 x 自己：和剩余各点配对，再加上单独一个点。
      --inside;
      ans[c] += left[c];
      --left[c];
      // 再结算挨着 x、不含父亲颜色的那一块，它有 k 个点。
      c = color[y];
      int k = left[c] - inside + next[i];
      left[c] -= k;
      ans[c] += k * left[c];
    }
    i = go;
  }
  // 根没有父亲，最后补上它自己的结算。
  if (n) ans[color[n]] += left[color[n]];
  return ans;
}

// 主程序
signed main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int n;
  cin >> n;
  vector<int> color(n + 1);
  for (int i = 1; i <= n; ++i) cin >> color[i];
  vector<array<int, 2>> edges(n - 1);
  for (auto& [x, y] : edges) cin >> x >> y;
  auto ans = color_path_counts(color, edges);
  for (int i = 1; i <= n; ++i) cout << ans[i] << '\n';
}
