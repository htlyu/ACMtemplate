#ifndef ACM_DP_INTERVAL_DP
#define ACM_DP_INTERVAL_DP
// 区间 dp 加四边形不等式优化：把 1..n 合并成一段，求最小总花费。
// f(l,r) = min(f(l,k) + f(k+1,r)) + w(l,r)，l ≤ k < r，f(i,i) = 0。
struct IntervalDp
{
  // f[r][l] 是最小花费，p[r][l] 是选中的 k，相同时取最小的 k。
  // 右端点写在前面，第 r 行只开 r+1 格，省一半内存。
  vector<vector<int>> f;
  // 用 32 位存，省内存。
  vector<vector<int32_t>> p;
  int cost(int l, int r) const { return f[r][l]; }
  int cut(int l, int r) const { return p[r][l]; }

  IntervalDp(int n, auto w) : f(n + 1), p(n + 1)
  {
    // r 从小到大，l 从大到小，用到的短区间都已算好。
    for (int r = 1; r <= n; ++r)
    {
      f[r].resize(r + 1);
      p[r].resize(r + 1);
      p[r][r] = r;
      for (int l = r - 1; l; --l)
      {
        // 最优的 k 夹在两个短一格的区间的最优 k 之间。
        // 不满足四边形不等式时，改成 from = l，to = r - 1。
        int from = cut(l, r - 1), to = min(cut(l + 1, r), r - 1);
        // 首个候选也可能大于全库的 inf。并列时保留最左切点。
        int best = LLONG_MAX, id = from;
        for (int k = from; k <= to; ++k)
        {
          // 换题改这里：在 k 处分成两半的花费。
          int now = cost(l, k) + cost(k + 1, r);
          if (now < best) best = now, id = k;
        }
        f[r][l] = best + w(l, r);
        p[r][l] = id;
      }
    }
  }
};
#endif
