#ifndef ACM_MATH_INVERSES
#define ACM_MATH_INVERSES
// 求 1 到 n 每个数模 p 的逆元，p 是质数，0 ≤ n < p。
inline vector<int> inverses(int n, int p)
{
  vector<int> inv(n + 1);
  if (n) inv[1] = 1;
  // p 除以 i 商 q 余 r，i 的逆元就是 -q 乘 r 的逆元。r 比 i 小，已经算过。
  for (int i = 2; i <= n; ++i) inv[i] = p - p / i * inv[p % i] % p;
  return inv;
}
#endif
