#ifndef ACM_MATH_EXGCD_FAST
#define ACM_MATH_EXGCD_FAST
namespace fast
{
// 满足 a * x + b * y = gcd 的一组结果。
struct Bezout
{
  int gcd, x, y;
};
// 扩展欧几里得：求最大公因数，同时求出 x、y。
inline Bezout exgcd(int a, int b)
{
  // 始终有：当前 a = 原a * x + 原b * y，
  // 当前 b = 原a * u + 原b * v。
  int x = 1, y = 0, u = 0, v = 1;
  while (b)
  {
    // 公因数已确定是 1，提前返回，少做一次除法。
    if (b == 1 || b == -1) return {1, b * u, b * v};
    // 减去 q 倍后两者互换。exchange(b, 新值) 改掉 b，返回 b 的旧值。
    int q = a / b;
    a = exchange(b, a % b);
    x = exchange(u, x - q * u);
    y = exchange(v, y - q * v);
  }
  // 让返回的 gcd 不为负。
  if (a < 0) return {-a, -x, -y};
  return {a, x, y};
}
} // namespace fast
#endif
