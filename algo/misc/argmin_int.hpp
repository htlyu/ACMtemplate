#ifndef ACM_MISC_ARGMIN_INT
#define ACM_MISC_ARGMIN_INT
// 整数区间 [l, r] 上先降后升的 f，求最小值最靠左的位置。
inline int argmin_int(int l, int r, auto f)
{
  while (l < r)
  {
    // midpoint 取偏向 l 的中点，区间含负数也对，所以 m+1 不超过 r。
    int m = midpoint(l, r);
    // 还在下坡，谷底在 m 右边；否则谷底是 m 或在它左边。
    // 换题改这里：求最靠左的山顶，把大于号改成小于号。
    if (f(m) > f(m + 1)) l = m + 1;
    else r = m;
  }
  return l;
}
#endif
