#ifndef ACM_MATH_SQUARE_ROOT_MOD
#define ACM_MATH_SQUARE_ROOT_MOD
// p 是质数，返回满足 x * x % p == a 的较小的 x，无解返回 -1。
int square_root_mod(int a, int p)
{
  if (a < 2) return a;
  for (int t = 1;; ++t)
  {
    if (t * t % p == a) return min(t, p - t);
    // 把 x 当成符号，见到 x² 就换成 a，求 x + t 的 (p - 1) / 2 次方。
    // 快速幂里 u * x + v 是当前结果，c * x + d 是底数。
    int u = 0, v = 1, c = 1, d = t;
    for (int k = p / 2, s; k; k /= 2)
    {
      // 两式相乘会出现 x²，s 是它的系数，换成 a 后并进常数项。
      if (k & 1) s = u * c % p, u = (u * d + v * c) % p, v = (v * d + s * a) % p;
      s = c * c % p, c = 2 * c * d % p, d = (d * d + s * a) % p;
    }
    // 有解时 u、v 恰好一个是 0。
    if (u && v) return -1;
    // u = 0 就换下一个 t。否则 u * x = ±1，两边乘 x 得 x = ±a * u。
    if (!u) continue;
    int x = u * a % p;
    return min(x, p - x);
  }
}
#endif
