#ifndef ACM_DP_ALIENS_TRICK
#define ACM_DP_ALIENS_TRICK
// WQS 二分：恰好选 k 个的最小总花费。
// solve(x) 表示每选一个多付 x、个数不限，返回 {最小总花费, 选的个数}。
inline int aliens_trick(int k, int lo, int hi, auto solve)
{
  i128 ans = -inf;
  // 上次选多了和选少了的个数（-1 是还没有），以及去掉附加费的花费。
  int many = -1, many_cost = 0;
  int few = -1, few_cost = 0;
  int x = lo;
  while (lo <= hi)
  {
    auto [sum, cnt] = solve(x);
    // 每个 x 算出的都不超过答案，取最大。x * k 可能超范围，用 i128。
    ans = max(ans, sum - (i128)x * k);
    if (cnt == k) break;
    if (cnt > k) lo = x + 1, many = cnt, many_cost = sum - x * cnt;
    else hi = x - 1, few = cnt, few_cost = sum - x * cnt;
    // 选多了加价，选少了降价。先试两端 lo 和 hi，
    // 之后用上面两种选法连线的斜率，再限制在 lo 到 hi 内。
    if (few < 0) x = hi;
    else x = max(lo, min(hi, (few_cost - many_cost) / (many - few)));
  }
  return ans;
}
#endif
