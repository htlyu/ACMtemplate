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

#ifndef ACM_MATH_CRT_FAST
#define ACM_MATH_CRT_FAST
namespace fast
{
// 答案是所有除以 modulus 余 residue 的数。
struct Congruence
{
  int residue, modulus;
};
// 合并多条“除以某数余几”的条件，每项是（模数，余数），
// 模数不必互质。条件矛盾时返回空。
inline optional<Congruence> crt(const vector<pair<int, int>>& equations)
{
  // 前面的条件合并后等价于：答案除以 m 余 x。
  int x = 0, m = 1;
  for (auto [n, a] : equations)
  {
    a %= n;
    if (a < 0) a += n;
    // 让 m 是较大的模数。小模数能整除它时，核对余数即可。
    if (n > m) swap(a, x), swap(m, n);
    if (m % n == 0)
    {
      if (x % n != a) return nullopt;
      continue;
    }
    // 设答案是 x + m * k，要让它除以 n 余 a。
    // 也就是 m * k 与 a - x 除以 n 的余数相同。
    // g 是 m、n 的最大公因数，a - x 不是它的倍数就无解。
    auto [g, u, v] = exgcd(m, n);
    int t = a - x;
    if (t % g) return nullopt;
    n /= g;
    // 不看正负号，t 小于 m，u 不超过新的 n，
    // 所以乘积不超过新周期 m * n，不会溢出。
    // 取最小的非负 k，这样新的 x 一定小于新的周期。
    int k = (t / g) * u % n;
    if (k < 0) k += n;
    x += m * k;
    m *= n;
  }
  return Congruence{x, m};
}
} // namespace fast
#endif
