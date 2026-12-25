#ifndef ACM_DP_KNAPSACK_RELAX
#define ACM_DP_KNAPSACK_RELAX
// 用 prev + value 更新 best。prev 为 -inf 表示这个状态走不到，跳过。
inline void knapsack_relax(int& best, int prev, int value)
{
  // 换题改这里：旧状态怎样更新新状态。
  if (prev != -inf) best = max(best, prev + value);
}
#endif

#ifndef ACM_DP_KNAPSACK_GROUP
#define ACM_DP_KNAPSACK_GROUP
// 分组背包：items 是一组 (体积, 价值)，最多取其中一件。
inline void knapsack_group(vector<int>& dp, const vector<pair<int, int>>& items)
{
  // old 是没取过本组的旧答案。只从 old 转移，一组就不会取到两件。
  auto old = dp;
  for (auto [v, w] : items)
    for (int j = v; j < ssize(dp); j++) knapsack_relax(dp[j], old[j - v], w);
}
#endif
