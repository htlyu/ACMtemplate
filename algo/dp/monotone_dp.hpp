#ifndef ACM_DP_MONOTONE_DP
#define ACM_DP_MONOTONE_DP
// 二分队列求 f[i] = min(f[j] + cost(j, i))，j < i，相同取最大的 j。
// 要求：较大的 j 在某个 i 不比较小的 j 差，i 再变大也一直不差。
// 返回 f 和 p，p[i] 是 f[i] 选中的 j。
inline auto monotone_dp(int n, auto cost)
{
  // f 的类型和 cost 的返回值一样。
  vector<decltype(cost(0LL, 1LL))> f(n + 1);
  // q[head..tail] 是还有用的候选 j，从小到大排。
  // q[k] 从位置 from[k] 起最优，管到 from[k + 1] - 1 为止。
  vector<int> p(n + 1), q(n + 1), from(n + 1);
  int head = 0, tail = 0;
  // 换题改这里：选 j 时 f[i] 的值。
  auto calc = [&](int j, int i) { return f[j] + cost(j, i); };
  // 在位置 i，新候选 j 是否赢旧候选 k，打平算赢。求最大值改成 >=。
  auto better = [&](int j, int k, int i) { return calc(j, i) <= calc(k, i); };
  for (int i = 1; i <= n; i++)
  {
    // 位置 i 已归下一个候选管，队头出队。之后队头只需管 i 后面的。
    while (head < tail && from[head + 1] <= i) head++;
    p[i] = q[head];
    f[i] = calc(p[i], i);
    if (i == n) break;
    from[head] = i + 1;
    // 新候选 i 入队。它在队尾那段的开头就赢，整段归它，队尾出队。
    while (head <= tail && better(i, q[tail], from[tail])) tail--;
    // 到 n 都赢不了队尾就不要 i，否则找 i 从哪个位置开始赢。
    if (head > tail) q[++tail] = i, from[tail] = i + 1;
    else if (better(i, q[tail], n))
    {
      // lo 处 i 还输，hi 处已赢。先跨步 1、2、4 找到 hi，再二分。
      int lo = from[tail], d = 1;
      while (lo + d < n && !better(i, q[tail], lo + d)) lo += d, d *= 2;
      int hi = min(lo + d, n);
      while (hi - lo > 1)
      {
        int mid = (lo + hi) / 2;
        if (better(i, q[tail], mid)) hi = mid;
        else lo = mid;
      }
      q[++tail] = i, from[tail] = hi;
    }
  }
  return pair{move(f), move(p)};
}
#endif
