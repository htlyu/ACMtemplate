#ifndef ACM_DP_KNAPSACK_RELAX
#define ACM_DP_KNAPSACK_RELAX
// 用 prev + value 更新 best。prev 为 -inf 表示这个状态走不到，跳过。
inline void knapsack_relax(int& best, int prev, int value)
{
  // 换题改这里：旧状态怎样更新新状态。
  if (prev != -inf) best = max(best, prev + value);
}
#endif
