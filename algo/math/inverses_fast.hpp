#ifndef ACM_MATH_INVERSES_FAST
#define ACM_MATH_INVERSES_FAST
namespace fast
{
// 求 1 到 n 每个数模 p 的逆元，p 是质数，0 ≤ n < p。
inline vector<int> inverses(int n, int p)
{
  vector<int> inv(n + 1);
  if (n) inv[1] = 1;
  // 先算不超过 p/2 的部分。q、r 是 p 除以奇数 i 的商和余数。
  int m = min(n, p / 2);
  for (int i = 2, q = 0, r = -1; i <= m; i++)
  {
    // i 是偶数：把 i/2 的逆元再除以 2。是奇数就先加 p 变偶数。
    int x = inv[i / 2];
    inv[i] = (x + (x & 1) * p) / 2;
    ++i;
    if (i > m) break;
    // i 是奇数：比上个奇数大 2，商不变时余数少 2q。
    // 余数减成负数，说明商变了，才重新做除法。
    r -= 2 * q;
    if (r < 0) q = p / i, r = p % i;
    inv[i] = p - q * inv[r] % p;
  }
  // 后一半：i 与 p-i 互为相反数，逆元也互为相反数。
  for (int i = m + 1; i <= n; i++) inv[i] = p - inv[p - i];
  return inv;
}
} // namespace fast
#endif
