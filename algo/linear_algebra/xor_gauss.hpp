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

#ifndef ACM_LINEAR_ALGEBRA_XOR_GAUSS
#define ACM_LINEAR_ALGEBRA_XOR_GAUSS
// 异或方程组。每行第 0 位是常数，第 1 到 n 位是系数。
template <class Row>
LinearSolution<bool> xor_gauss(vector<Row> a, int n,
                               vector<vector<bool>>* basis = nullptr)
{
  // m 是方程数，r 是已选出的主元行（负责消去某一列的行）个数。
  if (basis) basis->clear();
  int m = ssize(a) - 1, r = 0;
  // pos[i] 是第 i 个主元行负责的列号。
  vector<int> pos(m + 1);
  for (int j = 1; j <= n && r < m; ++j)
  {
    // 在还没选过的行里找第 j 列是 1 的，找不到就可以随便取。
    int p = r + 1;
    while (p <= m && !a[p][j]) ++p;
    if (p > m) continue;
    ++r;
    swap(a[r], a[p]);
    pos[r] = j;
    // 求全部解时顺便消去上方的 1，最后各主元列互相独立。
    if (basis)
      for (int i = 1; i < r; ++i)
        if (a[i][j]) a[i] ^= a[r];
    // 下面的行若第 j 列也是 1，异或主元行把它消成 0。
    for (int i = p + 1; i <= m; ++i)
      if (a[i][j]) a[i] ^= a[r];
  }
  // 剩下的行系数全是 0，常数却是 1，就是 0 = 1，无解。
  for (int i = r + 1; i <= m; ++i)
    if (a[i][0]) return {r, nullopt};
  // 从最后一个主元往回代，没有主元的未知量保持 0。
  // 换题改这里：只求特解时可预填自由元。求基时对特解异或相应基向量。
  vector<bool> x(n + 1);
  for (int i = r; i; --i)
  {
    bool v = a[i][0];
    for (int j = pos[i] + 1; !basis && j <= n; ++j)
      if (x[j]) v ^= a[i][j];
    x[pos[i]] = v;
  }
  // 让一个自由元为 1，其他自由元为 0。该列给出各主元的取值。
  for (int j = 1, i = 1; basis && j <= n; ++j)
    if (i <= r && pos[i] == j) ++i;
    else
    {
      auto& y = basis->emplace_back(n + 1);
      y[j] = true;
      for (int k = 1; k <= r; ++k) y[pos[k]] = a[k][j];
    }
  return {r, move(x)};
}
#endif
