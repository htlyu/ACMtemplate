#ifndef ACM_MISC_TERNARY_SEARCH
#define ACM_MISC_TERNARY_SEARCH
// 在 [l, r] 上找让 f 最大的位置，f 要先升后降。
inline long double argmax_real(long double l, long double r, auto f)
{
  // 每轮区间变成原来的三分之二，100 轮后只剩约 2.5e-18 倍。
  for (int it = 0; it < 100; it++)
  {
    long double x = l + (r - l) / 3, y = r - (r - l) / 3;
    // x、y 是三等分点。y 更高，山顶不在 x 左边，否则不在 y 右边。
    // 换题改这里：求山谷就把小于号改成大于号。
    if (f(x) < f(y)) l = x;
    else r = y;
  }
  return l;
}
#endif
