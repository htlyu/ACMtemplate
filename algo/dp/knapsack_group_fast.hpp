#ifndef ACM_DP_KNAPSACK_RELAX
#define ACM_DP_KNAPSACK_RELAX
// 用 prev + value 更新 best。prev 为 -inf 表示这个状态走不到，跳过。
inline void knapsack_relax(int& best, int prev, int value)
{
  // 换题改这里：旧状态怎样更新新状态。
  if (prev != -inf) best = max(best, prev + value);
}
#endif

#ifndef ACM_DP_KNAPSACK_GROUP_FAST
#define ACM_DP_KNAPSACK_GROUP_FAST
namespace fast
{
// 分组背包：items 是一组 (体积, 价值)，最多取其中一件。
inline void knapsack_group(vector<int>& dp, const vector<pair<int, int>>& items)
{
  // a 暂存一块新值，这样 dp 里读到的都是没取过本组的旧值。
  constexpr int B = 1024;
  int a[B];
  // 每块是容量 [l, r)，从大到小处理，算右边的块时左边还没被改。
  for (int r = ssize(dp); r > 0; r -= B)
  {
    int l = max(0LL, r - B);
    copy_n(dp.data() + l, r - l, a);
    for (auto [v, w] : items)
      for (int j = max(v, l); j < r; j++) knapsack_relax(a[j - l], dp[j - v], w);
    // 整组都试完，才把这一块的新值写回。
    copy_n(a, r - l, dp.data() + l);
  }
}
} // namespace fast
#endif
