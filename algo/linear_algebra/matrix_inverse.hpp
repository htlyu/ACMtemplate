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

#ifndef ACM_LINEAR_ALGEBRA_MATRIX_INVERSE
#define ACM_LINEAR_ALGEBRA_MATRIX_INVERSE
// 模质数的矩阵求逆，直接在 a 上改。a 下标从 1 开始，没有逆返回空。
inline optional<vector<vector<int>>> matrix_inverse(vector<vector<int>> a, int mod)
{
  // limit 是 mod 的倍数，减法变负时加一次就回到非负，
  // 余数不变，于是不用每步取模。
  int n = ssize(a) - 1, limit = mod * mod;
  for (auto& v : a)
    for (int& x : v) x = x % mod + limit;
  // p[k] 是第 k 步和第 k 行交换的行号。
  vector<int> p(n + 1);
  for (int k = 1; k <= n; ++k)
  {
    // 在第 k 行及以下，找第 k 列不为 0 的最靠上的一行。
    for (int i = n; i; --i)
    {
      a[i][k] %= mod;
      if (a[i][k] && i >= k) p[k] = i;
    }
    if (!p[k]) return nullopt;
    swap(a[k], a[p[k]]);
    // 整行除以 b[k]。第 k 列消完只剩一个 1，不必真的存，
    // 这个位置改存右边单位矩阵的第 k 列，所以先放 1。
    auto& b = a[k];
    int inv = exgcd(b[k], mod).x % mod + mod;
    b[k] = 1;
    for (int& x : b) x = x % mod * inv % mod;
    // 其他行减去 t 倍的第 k 行，第 k 列同样先换成 0。
    for (int i = 1; i <= n; ++i)
    {
      if (i == k || !a[i][k]) continue;
      auto& v = a[i];
      int t = v[k];
      v[k] = 0;
      for (int j = 1; j <= n; ++j)
      {
        int x = v[j] - t * b[j];
        v[j] = x < 0 ? x + limit : x;
      }
    }
  }
  // 前面换过行，结果要倒着把同样编号的列换回来。
  for (int i = 1; i <= n; ++i)
  {
    for (int k = n; k; --k) swap(a[i][k], a[i][p[k]]);
    for (int& x : a[i]) x %= mod;
  }
  return a;
}
#endif
