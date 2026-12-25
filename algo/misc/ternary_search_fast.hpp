#ifndef ACM_MISC_TERNARY_SEARCH_FAST
#define ACM_MISC_TERNARY_SEARCH_FAST
namespace fast
{
// 在 [l, r] 上找让 f 最大的位置，f 要先升后降。
inline long double argmax_real(long double l, long double r, auto f)
{
  // p 约为 0.618，满足 p*p = 1-p。x、y 是左右两个试探点。
  const long double p = (sqrtl(5) - 1) / 2;
  long double x = lerp(l, r, 1 - p), y = lerp(l, r, p);
  auto fx = f(x), fy = f(y);
  for (int it = 0; it < 136 && x < y; ++it)
  {
    // 右边更高，峰顶不在 x 左侧，丢掉 [l, x)，旧的 y 当新的 x。
    // 否则丢掉 (y, r]，旧的 x 当新的 y。每轮只需算一个新值。
    if (fx < fy) l = x, x = y, fx = fy, y = lerp(l, r, p), fy = f(y);
    else r = y, y = x, fy = fx, x = lerp(l, r, 1 - p), fx = f(x);
  }
  return midpoint(l, r);
}
} // namespace fast
#endif
