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

#ifndef ACM_DP_KNAPSACK_BOUNDED_FAST
#define ACM_DP_KNAPSACK_BOUNDED_FAST
namespace fast
{
// 多重背包：体积 v、价值 w 的物品最多取 count 件。
inline void knapsack_bounded(vector<int>& dp, int v, int w, int count)
{
  if (!count) return;
  int n = ssize(dp);
  if (count >= (n - 1) / v) return knapsack_unbounded(dp, v, w);
  if (count == 1) return knapsack_01(dp, v, w);
  // len、gain 是取满 count 件的总体积和总价值。
  int len = count * v, gain = count * w;
  // 每块是容量 [l, r)。从右往左处理，左边的块还是旧值。
  for (int r = n; r > 0; r -= len + v)
  {
    int l = max(0LL, r - len - v);
    // 起点在本块内：从小到大算，块长保证最多取 count 件。
    for (int j = l + v; j < r; ++j) knapsack_relax(dp[j], dp[j - v], w);
    if (!l) break;
    // 起点在左边的块：i 枚举除以 v 的每种余数，j 每次减 v。
    // 最右边 v 个容量够不到左边的块，所以 i 从 r - v - 1 开始。
    for (int i = r - v - 1; i >= r - 2 * v; --i)
    {
      // best 是从左块出发的最大价值。w 为负时它会越减越大，
      // 所以初值再加上 gain，保证不会被采用。
      int best = -inf + min(gain, 0LL);
      for (int j = i; j >= l; j -= v)
      {
        // 新增起点 j - len，正好取满 count 件。j 每减一次 v 就少取一件。
        if (j >= len && dp[j - len] != -inf) best = max(best, dp[j - len] + gain);
        dp[j] = max(dp[j], best);
        best -= w;
      }
    }
  }
}
} // namespace fast
#endif
