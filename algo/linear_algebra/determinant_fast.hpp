#ifndef ACM_LINEAR_ALGEBRA_DETERMINANT_FAST
#define ACM_LINEAR_ALGEBRA_DETERMINANT_FAST
namespace fast
{
// 行列式对 mod 取余，mod 不必是质数。a 下标从 1 开始。
inline int determinant(vector<vector<int>> a, int mod)
{
  int n = ssize(a) - 1, det = 1 % mod;
  // limit 是 mod 的倍数，且不小于 mod²。
  // 减法变负时加一次它就能变回非负，余数不受影响。
  int limit = inf / mod * mod;
  // v 暂存正在处理的第 j 行。
  vector<int> v(n + 1);
  for (int j = 1; j <= n; ++j)
  {
    for (int k = 1; k <= n; ++k) v[k] = limit + a[j][k] % mod;
    // 用前面的每一行 i，把 v 的第 i 列消成 0。
    for (int i = 1; i < j; ++i)
    {
      v[i] %= mod;
      // 两行像求最大公约数那样辗转相除，不用求逆元。
      while (v[i])
      {
        if (a[i][i])
        {
          int q = v[i] / a[i][i];
          for (int k = i + 1; k <= n; ++k)
          {
            int x = v[k] - q * a[i][k];
            v[k] = x < 0 ? x + limit : x;
          }
          v[i] %= a[i][i];
          if (!v[i]) break;
        }
        // 还有余数就交换两行，让更小的数当除数。
        // a[i][i] 是 0 时也直接交换。每换一次变一次号。
        for (int k = i; k <= n; ++k) v[k] = exchange(a[i][k], v[k] % mod);
        det = -det;
      }
    }
    for (int k = j; k <= n; ++k) a[j][k] = v[k] % mod;
  }
  // 左下方都已消成 0（没有写回 a），对角线相乘就是答案。
  for (int i = 1; i <= n; ++i) det = det * a[i][i] % mod;
  return det < 0 ? det + mod : det;
}
} // namespace fast
#endif
