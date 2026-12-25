#ifndef ACM_DP_HAMILTON_PATH
#define ACM_DP_HAMILTON_PATH
// 从点 1 出发，每个点恰好走一次的最小费用。back 为 true 时最后回到 1。
inline int shortest_hamilton(const vector<vector<int>>& w, bool back)
{
  int n = ssize(w) - 1;
  if (n == 1) return 0;
  // 点集 s 不含点 1，第 0 位代表点 2，第 1 位代表点 3，依此类推。
  // f[s][u]：s 里的点还没走，现在走到其中的 u，走完 s 最少再花多少。
  int all = (1LL << (n - 1)) - 1;
  vector<vector<int>> f(all + 1, vector<int>(n + 1, inf));
  // 从 v 出发，下一步走到 s 里的某个 u。不在 s 里的 u 费用是 inf。
  auto go = [&](int v, int s)
  {
    int best = inf;
    for (int u = 2; u <= n; ++u) best = min(best, w[v][u] + f[s][u]);
    return best;
  };
  // 换题改这里：只剩终点 u 时，还要花多少。
  for (int u = 2; u <= n; ++u) f[1LL << (u - 2)][u] = back ? w[u][1] : 0;
  for (int s = 1; s < all; ++s)
    for (int v = 2; v <= n; ++v)
    {
      // s 里还没有 v，就在最前面添上它：从 v 出发，再走完 s。
      int bit = 1LL << (v - 2);
      if (!(s & bit)) f[s | bit][v] = go(v, s);
    }
  // 有负费用时，走不通的值会比 inf 小一点，所以和 inf / 2 比。
  int ans = go(1, all);
  return ans < inf / 2 ? ans : inf;
}
#endif
