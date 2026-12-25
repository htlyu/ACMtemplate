#ifndef ACM_MATH_EXGCD
#define ACM_MATH_EXGCD
// 满足 a * x + b * y = gcd 的一组结果。
struct Bezout
{
  int gcd, x, y;
};
// 扩展欧几里得：求最大公因数，同时求出 x、y。
inline Bezout exgcd(int a, int b)
{
  // b 为 0 时最大公因数就是 a。a 是负数就取反，让 gcd 不为负。
  if (!b) return a < 0 ? Bezout{-a, -1, 0} : Bezout{a, 1, 0};
  // 下一层：b * x + (a % b) * y = d。a % b 就是 a - a / b * b。
  auto [d, x, y] = exgcd(b, a % b);
  return {d, y, x - a / b * y};
}
#endif
