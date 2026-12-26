#ifndef ACM_DP_PARTITION_COST_FAST
#define ACM_DP_PARTITION_COST_FAST
// 把所有元素分成若干组，cost[s] 是集合 s 放一组的费用，求最小总费用。
inline int min_partition_cost(const vector<int>& cost)
{
  // n 是元素个数，all 是全体元素的集合。half 是集合个数的一半。
  int all = cost.size() - 1, half = cost.size() / 2, n = bit_width((u64)all);
  if (!all) return 0;
  // 若全放一组时每个元素的平均费用最低，怎么分都不会更便宜。
  // 费用可以是 inf，乘上元素个数会超过 long long，用 i128。
  int i = 1;
  while (i < all && (i128)cost[i] * n >= (i128)cost[all] * popcount((u64)i)) ++i;
  if (i == all) return cost[all];
  // f[m] 是集合 m 的最小费用，m 不含编号最大的元素。
  vector<int> f(half, inf);
  int ans = cost[all];
  for (int m = 1; m < half; m++)
  {
    // 只有整组 m 比拆开更便宜时，才值得把它当一组去更新别人。
    if (f[m] > cost[m])
    {
      f[m] = cost[m];
      // rest 是编号比 m 的最大编号小、又不在 m 里的元素。
      int rest = 2 * bit_floor((u64)m) - 1 - m;
      // t 是 rest 的子集，已经分完，再加上 m 这一组。
      for (int t = rest; t; t = (t - 1) & rest)
        if (f[t] != inf) f[m | t] = min(f[m | t], f[t] + cost[m]);
    }
    // m 之外的元素（含编号最大的）合成最后一组。
    int a = f[m], b = cost[all ^ m];
    ans = min(ans, a == inf || b == inf ? inf : a + b);
  }
  return ans;
}
#endif
