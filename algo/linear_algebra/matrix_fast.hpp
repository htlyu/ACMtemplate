#ifndef ACM_LINEAR_ALGEBRA_MATRIX_FAST
#define ACM_LINEAR_ALGEBRA_MATRIX_FAST
namespace fast
{
// 取模矩阵：乘法与快速幂。
struct Matrix
{
  // rows 行 cols 列，a[i][j] 的下标从 1 开始，0 号位不用。
  int rows, cols, mod;
  vector<vector<int>> a;
  Matrix(int n, int m, int mod) : rows(n), cols(m), mod(mod)
  {
    a.assign(n + 1, vector<int>(m + 1));
  }
  auto& operator[](int i) { return a[i]; }
  auto& operator[](int i) const { return a[i]; }
  Matrix operator*(const Matrix& b) const
  {
    Matrix c(rows, b.cols, mod);
    // s[j] 是答案这一行第 j 列的累加和，加完才取一次模。
    // 一个乘积就能到 4e18，加几个便超出 long long，所以用 i128。
    vector<i128> s(b.cols + 1);
    for (int i = 1; i <= rows; ++i)
    {
      ranges::fill(s, 0);
      for (int k = 1; k <= cols; ++k)
      {
        // 左边这个数是 0，就不用乘右边的第 k 行。
        int x = a[i][k];
        if (!x) continue;
        for (int j = 1; j <= b.cols; ++j) s[j] += x * b[k][j];
      }
      // 元素有负数时，余数也可能是负的，补成 0 到 mod-1。
      for (int j = 1; j <= b.cols; ++j)
      {
        int x = s[j] % mod;
        c[i][j] = x < 0 ? x + mod : x;
      }
    }
    return c;
  }
  Matrix pow(int k) const
  {
    // c 从单位矩阵（对角线为 1，乘谁都不变）开始，b 是当前的幂。
    Matrix c(rows, rows, mod), b = *this;
    for (int i = 1; i <= rows; ++i) c[i][i] = 1 % mod;
    // k 的二进制哪一位是 1，就把对应的幂乘进答案。
    while (k)
    {
      if (k & 1) c = c * b;
      k >>= 1;
      if (k) b = b * b;
    }
    return c;
  }
};
} // namespace fast
#endif
