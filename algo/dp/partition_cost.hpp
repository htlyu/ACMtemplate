#ifndef ACM_DP_PARTITION_COST
#define ACM_DP_PARTITION_COST
// 把所有元素分成若干组，cost[s] 是集合 s 放一组的费用，求最小总费用。
inline int min_partition_cost(const vector<int>& cost)
{
  int all = cost.size() - 1, half = cost.size() / 2;
  if (!all) return 0;
  // f[m] 是把集合 m 分完的最小费用，m 不含编号最大的元素，所以只开一半。
  vector<int> f(half, inf);
  f[0] = 0;
  for (int m = 1; m < half; ++m)
  {
    // 整组 m 不比拆开便宜，就不用拿它当一组，能省很多时间。
    // 换题时这个判断也要跟着改：求最大改成 <=，求方案数去掉。
    if (cost[m] >= f[m]) continue;
    f[m] = cost[m];
    // rest 是编号比 m 的最大编号小、又不在 m 里的元素。
    int rest = 2 * bit_floor((u64)m) - 1 - m;
    // t 已经分完，再加上 m 这一组。换题改这里：转移式和取 min 的方式。
    for (int t = rest; t; t = (t - 1) & rest)
      if (f[t] != inf) f[m | t] = min(f[m | t], f[t] + cost[m]);
  }
  // 最后定全体里编号最大的元素：m 先分完，剩下的和它放一组。
  int ans = inf;
  for (int m = 0; m < half; ++m)
  {
    int a = f[m], b = cost[all ^ m];
    ans = min(ans, a == inf || b == inf ? inf : a + b);
  }
  return ans;
}
#endif
