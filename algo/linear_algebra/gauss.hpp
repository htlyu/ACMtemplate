#ifndef ACM_LINEAR_ALGEBRA_SOLUTION
#define ACM_LINEAR_ALGEBRA_SOLUTION
// 线性方程组的求解结果，gauss、gauss_mod 和 xor_gauss 都返回它。
template <class T> struct LinearSolution
{
  // 秩：真正有用、不能由别的方程推出的方程个数（只看系数）。
  int rank;
  // 无解时为空。有解时从 x[1] 起存一组解，能随便取的都取 0。
  optional<vector<T>> x;
  bool unique() const { return x && rank == ssize(*x) - 1; }
};
#endif

#ifndef ACM_LINEAR_ALGEBRA_GAUSS
#define ACM_LINEAR_ALGEBRA_GAUSS
// 实数高斯消元。a 从第 1 行、第 1 列开始存，第 n+1 列是常数。
inline LinearSolution<long double> gauss(vector<vector<long double>> a, int n,
                                         long double eps = 1e-12L)
{
  // m 是方程数，r 是已找到的主元（用来消去别行的系数）个数。
  int m = ssize(a) - 1, r = 0;
  // 每行除以最大的系数绝对值，免得各行大小悬殊。
  // 第 0 列空着，借来记本行右端参与消元的量级，判无解时用。
  for (int i = 1; i <= m; ++i)
  {
    long double v = 0;
    for (int j = 1; j <= n; ++j) v = max(v, abs(a[i][j]));
    if (v)
      for (int j = 1; j <= n + 1; ++j) a[i][j] /= v;
    a[i][0] = max(1.L, abs(a[i][n + 1]));
  }
  // col[i] 是第 i 行的主元在哪一列。
  vector<int> col(m + 1);
  for (int j = 1; j <= n && r < m; ++j)
  {
    // 在剩下的行里选第 j 列绝对值最大的，除以它误差较小。
    int p = r + 1;
    for (int i = p + 1; i <= m; ++i)
      if (abs(a[i][j]) > abs(a[p][j])) p = i;
    // 剩下的行里这一列都接近 0，这个未知量可以随便取。
    if (abs(a[p][j]) <= eps) continue;
    ++r;
    swap(a[r], a[p]);
    col[r] = j;
    // 从下面各行减去 t 倍的主元行，把第 j 列消成 0。
    for (int i = r + 1; i <= m; ++i)
    {
      long double t = a[i][j] / a[r][j];
      if (!t) continue;
      a[i][0] = max(a[i][0], abs(t) * a[r][0]);
      for (int k = j; k <= n + 1; ++k) a[i][k] -= t * a[r][k];
    }
  }
  // 剩下的行系数全当作 0，常数却明显不为 0，就是无解。
  for (int i = r + 1; i <= m; ++i)
    if (abs(a[i][n + 1]) > eps * a[i][0]) return {r, nullopt};
  // 从最后一个主元往回代，没有主元的未知量保持 0。
  vector<long double> x(n + 1);
  for (int i = r; i; --i)
  {
    int j = col[i];
    long double s = a[i][n + 1];
    for (int k = j + 1; k <= n; ++k) s -= a[i][k] * x[k];
    x[j] = s / a[i][j];
  }
  return {r, move(x)};
}
#endif
