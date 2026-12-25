#ifndef ACM_LINEAR_ALGEBRA_DETERMINANT
#define ACM_LINEAR_ALGEBRA_DETERMINANT
// 行列式对 mod 取余，mod 不必是质数。a 下标从 1 开始。
inline int determinant(vector<vector<int>> a, int mod)
{
  int n = ssize(a) - 1, det = 1;
  for (auto& row : a)
    for (int& x : row) x %= mod;
  for (int i = 1; i <= n; ++i)
  {
    // 用第 i 行把下面各行的第 i 列消成 0。
    for (int j = i + 1; j <= n; ++j)
      // 两行像求最大公约数那样辗转相除，不用求逆元。
      // 换题改这里：mod 是质数时，可以改成乘逆元的普通消元。
      while (a[j][i])
      {
        // 上面一行更小时 q 是 0，直接交换就行。
        int q = a[i][i] / a[j][i];
        if (q)
          for (int k = i; k <= n; ++k) a[i][k] = (a[i][k] - q * a[j][k]) % mod;
        // 余数更小，换到下面当除数。每交换一次两行，变一次号。
        swap(a[i], a[j]);
        det = -det;
      }
    // 左下方已全是 0，答案就是对角线的乘积。
    det = det * a[i][i] % mod;
    if (!det) return 0;
  }
  return (det % mod + mod) % mod;
}
#endif
