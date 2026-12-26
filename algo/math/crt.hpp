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

#ifndef ACM_MATH_CRT
#define ACM_MATH_CRT
// 答案是所有除以 modulus 余 residue 的数。
struct Congruence
{
  int residue, modulus;
};
// 合并多条条件，每项是（模数，余数）。条件矛盾时返回空。
inline optional<Congruence> crt(const vector<pair<int, int>>& equations)
{
  // 前面的条件合并后等价于：答案除以 m 余 x。
  int x = 0, m = 1;
  for (auto [n, a] : equations)
  {
    // x 非负。只有 a-x 可能越过下界时，才先给 a 换一个同余代表。
    if (a < LLONG_MIN + x) a = a % n + n;
    // 设答案是 x + m * k，要让它除以 n 余 a。
    // a - x 不是最大公因数 g 的倍数就无解。
    auto [g, u, v] = exgcd(m, n);
    if ((a - x) % g) return nullopt;
    n /= g;
    // x 能到 1e18，u 能到 n 那么大，相乘会超过 long long，用 i128。
    int k = (i128)((a - x) / g) * u % n;
    // 取最小的非负 k，这样新的 x 一定小于新的周期。
    if (k < 0) k += n;
    x += m * k;
    m *= n;
  }
  return Congruence{x, m};
}
#endif
