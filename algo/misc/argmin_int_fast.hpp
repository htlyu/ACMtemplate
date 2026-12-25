#ifndef ACM_MISC_ARGMIN_INT_FAST
#define ACM_MISC_ARGMIN_INT_FAST
namespace fast
{
// 整数区间 [l, r] 上先降后升的 f，求最小值最靠左的位置。
inline int argmin_int(int l, int r, auto f)
{
  if (l == r) return l;
  // m 离左边界 l-1 有 b 步，离右边界有 a+b 步，边界本身不查。
  // a、b 是相邻斐波那契数，右边界可能超出 r+1。
  int a = 1, b = 1;
  while (b * 2 + a <= r - l + 1) a = exchange(b, a + b);
  // best 始终是 f(m)，沿用它就不必重算。
  int m = l + b - 1;
  auto best = f(m);
  // a、b 的正负表示下一次往哪边试，正数向右。
  while (a)
  {
    // 试探点离 m 是旧的 a 步。换算后 b 就是这一步的步长。
    b = exchange(a, b - a);
    if (m + b <= r)
    {
      auto now = f(m + b);
      // 往右要严格更小才换，往左相等也换，这样得到最靠左的。
      if (b > 0 ? now < best : now <= best)
      {
        m += b;
        best = now;
        continue;
      }
    }
    // 试探点没赢或超出 r，它就成为新边界，下一步换方向。
    a = -a, b = -b;
  }
  return m;
}
} // namespace fast
#endif
