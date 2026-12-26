#ifndef ACM_DP_HAMILTON_PATH
#define ACM_DP_HAMILTON_PATH
// 从点 1 出发，每个点恰好走一次。back 为 true 时最后回到 1。
// 如需最优路线，传 &path。无解清空，单点只返回 {1}。
inline int shortest_hamilton(const vector<vector<int>>& w, bool back,
                             vector<int>* path = nullptr)
{
  int n = ssize(w) - 1;
  if (path) *path = {1};
  if (n == 1) return 0;
  // 点集 s 的第 0 位代表点 2。row(s)[u] 只在 u 属于 s 时使用，
  // 因而 s 与补集可以共用一行，存从 u 开始走完 s 所需的最小费用。
  int all = (1LL << (n - 1)) - 1;
  vector<int> f((all / 2 + 1) * (n + 1));
  auto row = [&](int s) { return f.data() + min(s, all - s) * (n + 1); };
  auto go = [&](int v, int s)
  {
    pair<int, int> best{inf, 0};
    auto a = row(s);
    for (int t = s; t; t &= t - 1)
    {
      int u = countr_zero((u64)t) + 2;
      if (a[u] == inf || w[v][u] == inf) continue;
      int x = w[v][u] + a[u];
      if (x < best.first) best = {x, u};
    }
    return best;
  };
  // 换题改这里：只剩终点 u 时，还要花多少。
  for (int u = 2; u <= n; ++u) row(1LL << (u - 2))[u] = back ? w[u][1] : 0;
  for (int s = 1; s < all; ++s)
    for (int t = all ^ s; t; t &= t - 1)
    {
      int v = countr_zero((u64)t) + 2;
      row(s | (t & -t))[v] = go(v, s).first;
    }
  int ans = go(1, all).first;
  if (path && ans == inf) path->clear();
  else if (path)
  {
    for (int s = all; s;)
    {
      int u = go(path->back(), s).second;
      path->push_back(u);
      s ^= 1LL << (u - 2);
    }
    if (back) path->push_back(1);
  }
  return ans;
}
#endif
