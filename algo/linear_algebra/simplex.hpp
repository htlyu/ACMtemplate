#ifndef ACM_LINEAR_ALGEBRA_SIMPLEX
#define ACM_LINEAR_ALGEBRA_SIMPLEX
// 线性规划：变量 x[1..n] 都不小于 0，让 a[0][j] * x[j] 的和最大。
// 第 i 行表示 a[i][j] * x[j] 的和不超过 a[i][0]，a[0][0] 填 0。
// 返回 {最大值, 解}，无解时是 {-inf, {}}，能无限大时是 {inf, {}}。
inline pair<double, vector<double>> simplex(vector<vector<double>> a, double eps = 1e-9)
{
  int m = ssize(a) - 1, n = ssize(a[0]) - 1;
  // 每行除以自己最大的系数，减小误差，限制的含义不变。
  // 第 0 行最后处理，循环结束时 s 是目标缩小的倍数。
  double s = 1;
  for (int i = m; i >= 0; --i)
  {
    s = 0;
    for (int j = 1; j <= n; ++j) s = max(s, abs(a[i][j]));
    if (s == 0) s = 1;
    for (double& x : a[i]) x /= s;
  }
  // 几行同时减到 0 时，走一步可能原地不动，一直打转。
  // 所以右边的数各加一点点随机数，把它们错开。
  // 第 n+1 列存没加过的数，跟着一起算，答案从这一列读。
  mt19937 rng(1);
  auto noise = [&] { return (rng() + 1.0) / 4e9; };
  for (auto& v : a)
  {
    v.push_back(v[0]);
    // 每行独立定扰动量级。很松的大上界不应改变小约束的先后。
    v[0] += max(1000., abs(v[0])) * 1e-14 * noise();
  }
  // 变量 n+i 是第 i 个不等式的余量，也就是右边减左边。
  // 列上的变量取 0，行上的变量等于这一行的第 0 列。
  vector<int> col(n + 1), row(m + 1);
  iota(col.begin(), col.end(), 0);
  iota(row.begin(), row.end(), n);
  // 只用本行相减过的量估计误差。最后一格留给临时目标行。
  vector<double> err(m + 2, 1e-11);
  // 让第 r 行和第 c 列的变量互换身份，再把各行改写成新的式子。
  auto pivot = [&](int r, int c)
  {
    swap(row[r], col[c]);
    double t = exchange(a[r][c], 1);
    for (double& x : a[r]) x /= t;
    for (int i = 0; i < ssize(a); ++i)
      if (i != r && a[i][c] != 0)
      {
        double q = exchange(a[i][c], 0);
        err[i] = max(err[i], abs(q * a[r][0]) * 1e-14);
        for (int j = 0; j <= n + 1; ++j) a[i][j] -= q * a[r][j];
      }
  };
  // 第一阶段：消掉第 0 列的负数，得到一组满足所有不等式的解。
  // 末尾临时加一行目标：正系数当 0，再都减一个不到 0.002 的
  // 随机正数，同样是为了不打转。
  a.push_back(a[0]);
  for (double& x : a.back()) x = min(x, 0.0) - noise() / 1000;
  while (true)
  {
    int r = 0, c = 0;
    // 找最负的一行。小到和舍入误差差不多的负数不算。
    for (int i = 1; i <= m; ++i)
      if (a[i][0] < -err[i] && (!r || a[i][0] < a[r][0])) r = i;
    if (!r) break;
    // 选比值最小的列，临时目标的各项才能保持不为正。
    for (int j = 1; j <= n; ++j)
      if (a[r][j] < -eps && (!c || a.back()[j] / a[r][j] < a.back()[c] / a[r][c])) c = j;
    if (!c) return {-inf, {}};
    pivot(r, c);
  }
  a.pop_back();
  // 第二阶段：每次挑目标系数最大的变量，把它尽量调大。
  while (true)
  {
    int r = 0, c = 0;
    for (int j = 1; j <= n; ++j)
      if (a[0][j] > (c ? a[0][c] : eps)) c = j;
    if (!c) break;
    // 比值是这一行允许它涨到多少，取最小的。
    for (int i = 1; i <= m; ++i)
      if (a[i][c] > eps && (!r || a[i][0] / a[i][c] < a[r][0] / a[r][c])) r = i;
    if (!r) return {inf, {}};
    pivot(r, c);
  }
  // 在行上的变量才可能不是 0，值在这一行的第 n+1 列。
  vector<double> x(n + 1);
  for (int i = 1; i <= m; ++i)
    if (row[i] <= n) x[row[i]] = a[i][n + 1];
  // 第 0 行存的是目标值的相反数。写成 0 减，免得输出 -0。
  return {0 - a[0][n + 1] * s, x};
}
#endif
