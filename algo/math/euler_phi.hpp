#ifndef ACM_MATH_EULER_PHI
#define ACM_MATH_EULER_PHI
// 单个数的欧拉函数：1 到 n 中有几个数与 n 互质。
inline int euler_phi(int n)
{
  int ans = n;
  // 试除找质因子 p，依次试 2、3、5、7、9……
  for (int p = 2; p * p <= n; p += p % 2 + 1)
    if (n % p == 0)
    {
      // 去掉 p 的倍数，它们占 1/p。
      ans -= ans / p;
      while (n % p == 0) n /= p;
    }
  // 还剩大于 1 的数，它就是最后一个质因子。
  return n > 1 ? ans - ans / n : ans;
}

// 线性筛：一次求出 1 到 n 每个数的欧拉函数。
inline vector<int> euler_phi_table(int n)
{
  // phi 为 0 表示还没填过。
  vector<int> phi(n + 1), primes;
  phi[1] = 1;
  for (int x = 2; x <= n; ++x)
  {
    // 轮到 x 时还没填过，说明 x 是质数。
    if (!phi[x]) phi[x] = x - 1, primes.push_back(x);
    // 每个合数只由它的最小质因子 p 填一次。
    for (int p : primes)
    {
      if (x * p > n) break;
      // x 已含 p 就乘 p，并且到此为止。不含就乘 p - 1。
      if (x % p == 0)
      {
        phi[x * p] = phi[x] * p;
        break;
      }
      phi[x * p] = phi[x] * (p - 1);
    }
  }
  return phi;
}

// 指数特别大时求幂，对固定的模数 m 取余。
struct EulerPower
{
  // phi[0] 是 m，后一项是前一项的欧拉函数，直到变成 1。
  vector<int> phi;
  explicit EulerPower(int m) : phi{m}
  {
    do phi.push_back(euler_phi(phi.back()));
    while (phi.back() > 1);
  }
  // 特殊取余：x 不小于 m 时多留一个 m，用来记住它够大。
  static int clip(int x, int m) { return x < m ? x : x % m + m; }
  // 快速幂，每次取余都用 clip。
  static int power(int a, int e, int m)
  {
    int ans = 1;
    a = clip(a, m);
    for (; e; e /= 2)
    {
      if (e % 2) ans = clip(ans * a, m);
      a = clip(a * a, m);
    }
    return ans;
  }
  // a 的 b 次方，b 是很长的十进制数。
  int big(int a, const string& b) const
  {
    int e = 0;
    for (char c : b) e = clip(e * 10 + c - '0', phi[1]);
    return power(a, e, phi[0]) % phi[0];
  }
  // 幂塔：a[l] 的 a[l+1] 次方的……a[r] 次方，从最上面的 a[r] 算起。
  int tower(const vector<int>& a, int l, int r) const
  {
    // 第 k 层对 phi[k] 取余。模数到 1 以后，更高的层不影响答案。
    int e = 1;
    for (int k = min<int>(r - l, ssize(phi) - 1); k >= 0; --k)
      e = power(a[l + k], e, phi[k]);
    return e % phi[0];
  }
};
#endif
