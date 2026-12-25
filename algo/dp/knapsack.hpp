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
