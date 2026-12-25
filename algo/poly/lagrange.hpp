#ifndef ACM_POLY_MOD_POLY
#define ACM_POLY_MOD_POLY
// 系数用 32 位存，省内存也更快。两个系数相乘前要先转成 int。
using u32 = unsigned;
using Poly = vector<u32>;
// 换模数改这里，必须是质数。用到 ntt 的模板不能换。
const int mod = 998244353;
// a 的 b 次方。只写 qpow(a) 就是 a 的逆元。
int qpow(int a, int b = mod - 2)
{
  int r = 1;
  for (; b; b /= 2, a = a * a % mod)
    if (b % 2) r = r * a % mod;
  return r;
}
#endif

#ifndef ACM_POLY_LAGRANGE
#define ACM_POLY_LAGRANGE
// 已知 y[i] = f(i)，i 从 0 到 n-1，f 的次数小于 n，返回 f(k)。
int lagrange_at(const Poly& y, int k)
{
  int n = y.size(), s = 0, p = 1, fac = 1;
  k %= mod;
  // 答案是 n 项的和。所有项先同乘 (n-1)! 的平方，中途就不用求逆元，
  // 最后再除掉。fac 用来求 (n-1)!。
  for (int i = 0; i < n; ++i)
  {
    // 第 i 项是 y[i] 乘 p，再乘所有 j > i 的 (j - k) · j。
    // p 是所有 j < i 的 (k - j)(n-1-j) 之积。后一半等走到 j 时再乘到 s 上。
    s = ((i - k) * i % mod * s + p * y[i]) % mod;
    p = (k - i) * (n - 1 - i) % mod * p % mod;
    if (i) fac = fac * i % mod;
  }
  return (s * qpow(fac * fac % mod) % mod + mod) % mod;
}
// 求次数小于 n、经过所有点 (x[i], y[i]) 的多项式的系数，x 两两不同。
Poly lagrange_interpolate(const Poly& x, Poly y)
{
  int n = x.size();
  // 先逐个加点。M 是已加各点的 (X - x[i]) 的乘积，w[j] 是 M 在 x[j] 的值。
  // y 直接改成答案：y[j] 先存第 j 个点还差多少，轮到它时换成 M 的倍数。
  Poly w(n, 1);
  for (int i = 0; i < n; ++i)
  {
    // 加上 y[i] 倍的 M，正好补上第 i 个点，又不影响前面的点。
    y[i] = y[i] * qpow(w[i]) % mod;
    int c = mod - y[i], v = mod - x[i];
    for (int j = i + 1; j < n; ++j)
    {
      y[j] = (y[j] + c * w[j]) % mod;
      w[j] = (x[j] + v) * w[j] % mod;
    }
  }
  // 再从后往前展开：每次把已有的多项式乘 (X - x[i])，加上 y[i]。
  // y[j] 从 i 开始依次存它的系数，做完 i = 0 就是答案。
  for (int i = n - 2; i >= 0; --i)
  {
    int v = mod - x[i];
    for (int j = i; j < n - 1; ++j) y[j] = (y[j] + v * y[j + 1]) % mod;
  }
  return y;
}
#endif
