#ifndef ACM_DP_MONOTONE_DP_FAST
#define ACM_DP_MONOTONE_DP_FAST
namespace fast
{
// 求 f[i] = min(f[j] + cost(j, i))，j < i，结果相同取最大的 j。
// 要求：较大的 j 在某个 i 不比较小的 j 差，i 再变大也一直不差。
// 返回 f 和 p，p[i] 是 f[i] 选中的 j。
inline auto monotone_dp(int n, auto cost)
{
  vector<decltype(cost(0LL, 1LL))> f(n + 1);
  vector<int> p(n + 1);
  // 下面把 i 叫行，j 叫列。第 h 层用 l[h] 记扫描到的列（本层编号），
  // 用 t[h] 记栈顶位置。
  int l[64]{}, t[64]{};
  auto val = [&](int j, int i) { return f[j] + cost(j, i); };
  // 先试简单情况：手里只留一个候选 j。第 i 行多出新列 i-1，
  // 它现在就不差，就换成它。它到第 n 行仍更差，就丢掉。
  // 现在差、到第 n 行却不差，才转到下面。
  for (int i = 1, j = 0; i <= n; i++)
  {
    f[i] = val(j, i);
    if (i > 1)
    {
      if (auto y = val(i - 1, i); y <= f[i]) j = i - 1, f[i] = y;
      else if (val(i - 1, n) <= val(j, n)) break;
    }
    p[i] = j;
    if (i == n) return pair{move(f), move(p)};
  }
  // 一般情况，从头重算。第 h 层只看 d = 2^h 的倍数行，层层减半。
  // q 存每层留下的列，各层的栈交错放在同一个数组里。
  vector<int> q(n);
  for (int h = 0, d = 1; d <= n; h++, d *= 2) t[h] = d, p[d] = 0, f[d] = val(0, d);
  for (int i = 1; i < n; i++)
  {
    int d = 1, h = 0;
    // 本层编号 j 对应的真正列号。
    auto col = [&](int j) { return h ? q[j + d / 2] : j; };
    // 每凑够两列就交给下一层，用栈淘汰没用的列。
    // 栈的格子 k 是 d 的奇数倍，对应第 k+d 行。
    // f[k] 还没定下来，先借来存列 q[k] 在第 k+d 行的值。
    while (!(i & d) && i + 2 * d <= n)
    {
      int& k = t[h];
      for (int x : {col(i - d), col(i)})
      {
        // 新列在栈顶对应的行不差，以后也不差，栈顶可以删。
        while (k >= i + d && val(x, k + d) <= f[k]) k -= 2 * d;
        if (k + 3 * d <= n) k += 2 * d, q[k] = x, f[k] = val(x, k + d);
      }
      d *= 2;
      h++;
    }
    // 从深层往回，每层定下第 r = i+d 行。
    // r 是 d 的偶数倍：下一层已算过，只差本层的列 i，补比一次。
    // r 是 d 的奇数倍：最优列夹在上下两个偶数倍行的最优列之间。
    // 下面没有行时，右边界 b 就取本层的列 i。
    for (; d; d /= 2, h--)
    {
      int &a = l[h], r = i + d;
      if (i & d)
      {
        auto y = h ? f[r - d / 2] : val(i, r);
        if (y <= f[r]) a = i, p[r] = col(i), f[r] = y;
      }
      else
      {
        int b = r + d <= n ? p[r + d] : col(i);
        p[r] = col(a);
        f[r] = val(p[r], r);
        while (col(a) < b)
        {
          a += d;
          int x = col(a);
          if (auto y = val(x, r); y <= f[r]) p[r] = x, f[r] = y;
        }
      }
    }
  }
  return pair{move(f), move(p)};
}
} // namespace fast
#endif
