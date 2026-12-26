#ifndef ACM_DP_KNAPSACK_RELAX
#define ACM_DP_KNAPSACK_RELAX
// 用 prev + value 更新 best。prev 为 -inf 表示这个状态走不到，跳过。
inline void knapsack_relax(int& best, int prev, int value)
{
  // 换题改这里：旧状态怎样更新新状态。
  if (prev != -inf) best = max(best, prev + value);
}
#endif

#ifndef ACM_DP_KNAPSACK
#define ACM_DP_KNAPSACK
// 01 背包：加入一件体积 v、价值 w 的物品，最多取一次。
// 容量从大到小，读到的 dp[j - v] 还没算过这件物品。
inline void knapsack_01(vector<int>& dp, int v, int w)
{
  for (int j = ssize(dp) - 1; j >= v; j--) knapsack_relax(dp[j], dp[j - v], w);
}
// 完全背包：能取任意多次。从小到大，dp[j - v] 取过后还能再取。
inline void knapsack_unbounded(vector<int>& dp, int v, int w)
{
  for (int j = v; j < ssize(dp); j++) knapsack_relax(dp[j], dp[j - v], w);
}
#endif

#ifndef ACM_DP_KNAPSACK_BOUNDED
#define ACM_DP_KNAPSACK_BOUNDED
// 多重背包：体积 v、价值 w 的物品最多取 count 件，用单调队列优化。
inline void knapsack_bounded(vector<int>& dp, int v, int w, int count)
{
  if (!count) return;
  if (count == 1) return knapsack_01(dp, v, w);
  int n = ssize(dp);
  // 件数上限不低于背包能装下的件数，等于不限次数。
  if (count >= (n - 1) / v) return knapsack_unbounded(dp, v, w);
  // 队列每项是 (k, 旧的 dp[r + k * v] - k * w)，第二个数从大到小。
  vector<pair<int, int>> q((n - 1) / v + 1);
  // 容量按除以 v 的余数 r 分组，组内第 k 个容量是 j = r + k * v。
  for (int r = 0; r < v; r++)
  {
    int head = 0, tail = 0;
    for (int k = 0, j = r; j < n; k++, j += v)
    {
      // 旧的 dp[j] 入队，先从队尾去掉不比它大的，它们不会再有用。
      if (dp[j] != -inf)
      {
        int x = dp[j] - k * w;
        while (head < tail && q[tail - 1].second <= x) tail--;
        q[tail++] = {k, x};
      }
      // 队头离得太远，要取超过 count 件才能到 j，去掉。
      while (head < tail && q[head].first < k - count) head++;
      // 队头就是最大值，补上 k * w 得到新的 dp[j]。
      if (head < tail) dp[j] = q[head].second + k * w;
    }
  }
}
#endif
