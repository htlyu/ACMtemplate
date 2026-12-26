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

#ifndef ACM_MATH_EXGCD
#define ACM_MATH_EXGCD
// 满足 a * x + b * y = gcd 的一组结果。
struct Bezout
{
  int gcd, x, y;
};
// 扩展欧几里得：求最大公因数，同时求出 x、y。
inline Bezout exgcd(int a, int b)
{
  // b 为 0 时最大公因数就是 a。a 是负数就取反，让 gcd 不为负。
  if (!b) return a < 0 ? Bezout{-a, -1, 0} : Bezout{a, 1, 0};
  // 下一层：b * x + (a % b) * y = d。a % b 就是 a - a / b * b。
  auto [d, x, y] = exgcd(b, a % b);
  return {d, y, x - a / b * y};
}
#endif

#ifndef ACM_LINEAR_ALGEBRA_GAUSS_MOD
#define ACM_LINEAR_ALGEBRA_GAUSS_MOD
// 比普通结果多一个 basis：给 x 加上它们的任意倍数，仍然是解。
struct GaussModSolution : LinearSolution<int>
{
  vector<vector<int>> basis;
};
// 模质数的高斯消元。a 从第 1 行、第 1 列开始存，第 n+1 列是常数。
inline GaussModSolution gauss_mod(vector<vector<int>> a, int n, int mod,
                                  bool need_basis = true)
{
  // limit 是 mod 的倍数，减法变负时加一次就回到非负，
  // 余数不变，于是不用每步取模。
  int r = 0, limit = mod * mod;
  bool ok = true;
  // p[j] 是负责消去第 j 个未知量的行号，0 表示还没有。
  vector<int> p(n + 1);
  for (int i = 1; i < ssize(a); ++i)
  {
    auto& v = a[i];
    for (int& x : v) x = x % mod + limit;
    // 从左到右，用已有的行把 v 的系数逐个消成 0。
    int j = 1;
    for (; j <= n; ++j)
    {
      v[j] %= mod;
      int t = v[j];
      if (!t) continue;
      if (!p[j]) break;
      auto& b = a[p[j]];
      for (int k = j + 1; k <= n + 1; ++k)
      {
        int x = v[k] - t * b[k];
        v[k] = x < 0 ? x + limit : x;
      }
    }
    // 系数全消没了，常数却不是 0，就是矛盾。
    if (j > n)
    {
      if (v[n + 1] % mod) ok = false;
      continue;
    }
    // 第 j 列还没人负责，就交给这一行，并把这个系数除成 1。
    p[j] = i;
    ++r;
    int t = exgcd(v[j], mod).x % mod + mod;
    for (int k = j; k <= n + 1; ++k) v[k] = v[k] % mod * t % mod;
  }
  if (!ok) return {{r, nullopt}, {}};
  // 没有行负责的未知量可以随便取，列号放进 rest，各对应一个 basis。
  GaussModSolution res{{r, vector<int>(n + 1)}, {}};
  // 只要特解或秩时，不分配 n−r 个长 n 的向量。
  vector<int> rest;
  for (int j = 1; need_basis && j <= n; ++j)
  {
    if (p[j]) continue;
    rest.push_back(j);
    res.basis.push_back(vector<int>(n + 1));
    res.basis.back()[j] = 1;
  }
  // 常数列也要跟着算，放在 rest 最后。
  rest.push_back(n + 1);
  // 从后往前，把别的行负责的未知量也消掉，只剩 rest 这些列有数。
  for (int j = n; j; --j)
  {
    if (!p[j]) continue;
    auto& v = a[p[j]];
    for (int k = j + 1; k <= n; ++k)
    {
      int t = v[k];
      if (!t || !p[k]) continue;
      auto& b = a[p[k]];
      for (int c : rest)
      {
        int x = v[c] - t * b[c];
        v[c] = x < 0 ? x + limit : x;
      }
    }
    for (int c : rest) v[c] %= mod;
    // 随便取的都取 0，第 j 个未知量就是常数。
    // 求 basis 时常数当成 0，取 1 的那个移到右边，要变号。
    (*res.x)[j] = v[n + 1];
    for (int i = 0; i < ssize(res.basis); ++i) res.basis[i][j] = (mod - v[rest[i]]) % mod;
  }
  return res;
}
#endif
