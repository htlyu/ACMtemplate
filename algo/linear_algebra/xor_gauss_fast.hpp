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

#ifndef ACM_LINEAR_ALGEBRA_XOR_GAUSS_FAST
#define ACM_LINEAR_ALGEBRA_XOR_GAUSS_FAST
namespace fast
{
// 异或方程组。每行第 0 位是常数，第 1 到 n 位是系数。
template <class Row> LinearSolution<bool> xor_gauss(vector<Row> a, int n)
{
  // m 是方程数，r 是秩，也就是已有几行负责消元。
  int m = ssize(a) - 1, r = 0;
  // p[j] 是负责消去第 j 个未知量的行号，0 表示还没有。
  vector<int> p(n + 1);
  bool ok = true;
  for (int i = 1; i <= m; ++i)
  {
    // 不断找这一行首个系数 1，已有行负责这一列就异或消掉。
    int j = 0;
    while (true)
    {
      // g++ 的 bitset 和 DynamicBitset 函数名不同，都是找下一个 1。
      if constexpr (requires { a[i]._Find_next(j); }) j = a[i]._Find_next(j);
      else j = a[i].find_next(j);
      if (j > n || !p[j]) break;
      a[i] ^= a[p[j]];
    }
    // 还剩系数就由它负责第 j 列。系数全空而常数是 1，则矛盾。
    if (j <= n) p[j] = i, ++r;
    else if (a[i][0]) ok = false;
  }
  if (!ok) return {r, nullopt};
  vector<bool> x(n + 1);
  if (r)
  {
    // y 的第 0 位固定为 1，用来带上常数，其余位存已求出的解。
    // 两行按位与后数 1 的个数，奇偶性就是当前未知量的值。
    auto y = a[1];
    y.reset().set(0);
    for (int j = n; j; --j)
      if (p[j])
      {
        x[j] = (a[p[j]] & y).count() & 1;
        y.set(j, x[j]);
      }
  }
  return {r, move(x)};
}
} // namespace fast
#endif
