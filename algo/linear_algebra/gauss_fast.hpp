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

#ifndef ACM_LINEAR_ALGEBRA_GAUSS_FAST
#define ACM_LINEAR_ALGEBRA_GAUSS_FAST
namespace fast
{
// 实数高斯消元。a 从第 1 行、第 1 列开始存，第 n+1 列是常数。
inline LinearSolution<long double> gauss(vector<vector<long double>> a, int n,
                                         long double eps = 1e-12L)
{
  // m 是方程数，r 是已找到的主元（用来消去别行的系数）个数。
  int m = ssize(a) - 1, r = 0;
  // 每行除以最大的系数绝对值，免得各行大小悬殊。
  // b[0] 借来记这一行常数的舍入误差大约有多大。
  for (int i = 1; i <= m; ++i)
  {
    auto& b = a[i];
    long double v = 0;
    for (int j = 1; j <= n; ++j) v = max(v, abs(b[j]));
    if (v)
      for (int j = 1; j <= n + 1; ++j) b[j] /= v;
    b[0] = abs(b[n + 1]) * numeric_limits<long double>::epsilon();
  }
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
    auto& u = a[r];
    // 从下面各行减去 t 倍的主元行，误差也跟着累加。
    for (int i = r + 1; i <= m; ++i)
      if (a[i][j])
      {
        auto& b = a[i];
        long double t = b[j] / u[j];
        b[0] += abs(t) * u[0];
        for (int k = j + 1; k <= n + 1; ++k) b[k] -= t * u[k];
      }
    // 这一行的误差已用完，0 号位改存主元在哪一列。
    u[0] = j;
  }
  // 剩下的行系数全当作 0，常数却明显不为 0，就是无解。
  // 允许的偏差是 eps 加上累计误差的 err 倍。
  long double err = 4 * (r + 1);
  for (int i = r + 1; i <= m; ++i)
    if (abs(a[i][n + 1]) > eps + err * a[i][0]) return {r, nullopt};
  // 从最后一个主元往回代，没有主元的未知量保持 0。
  vector<long double> x(n + 1);
  for (int i = r; i; --i)
  {
    auto& b = a[i];
    int j = b[0];
    for (int k = j + 1; k <= n; ++k) b[n + 1] -= b[k] * x[k];
    x[j] = b[n + 1] / b[j];
  }
  return {r, move(x)};
}
} // namespace fast
#endif
