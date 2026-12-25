#ifndef ACM_MATH_MOBIUS
#define ACM_MATH_MOBIUS
// 线性筛求 1 到 n 的莫比乌斯函数，并用质数表做反演。
struct Mobius
{
  // mu[x]：x 含重复质因子时是 0，否则有奇数个质因子是 -1，偶数个是 1。
  vector<int> mu, primes;
  // 2 表示还没填过。
  explicit Mobius(int n) : mu(n + 1, 2)
  {
    mu[0] = 0;
    mu[1] = 1;
    for (int x = 2; x <= n; ++x)
    {
      // 轮到 x 时还没填过，说明 x 是质数。
      if (mu[x] == 2) mu[x] = -1, primes.push_back(x);
      // 每个合数只由它的最小质因子 p 填一次。
      for (int p : primes)
      {
        if (x * p > n) break;
        // x 已含 p，再乘 p 就重复了，填 0。
        mu[x * p] = x % p ? -mu[x] : 0;
        if (x % p == 0) break;
      }
    }
  }
  // 反演：已知 f[x] 是 x 的所有约数 d 的 g[d] 之和，把 f 原地变成 g。
  // f 的长度不能超过 mu 的长度。
  void inverse(vector<int>& f) const
  {
    int n = f.size() - 1;
    for (int p : primes)
    {
      if (p > n) break;
      // 倒着减，f[i] 才没被这个 p 改过。换题改这里：减完取模。
      for (int i = n / p; i; --i) f[i * p] -= f[i];
    }
  }
};

// 整除分块：把 d 分成若干段 [l, r]，同一段里 n / d 和 m / d 都不变。
// 每段调用一次 go(l, r, n / l, m / l)。只有一个数时让 m = n。
inline void mobius_blocks(int n, int m, auto go)
{
  for (int l = 1, r; l <= min(n, m); l = r + 1)
  {
    int a = n / l, b = m / l;
    r = min(n / a, m / b);
    go(l, r, a, b);
  }
}

// 对所有 1 ≤ i ≤ n、1 ≤ j ≤ m，求 f(gcd(i, j)) 之和。
// s 是 f 反演后的前缀和。换题改中间一行，a 是 n / d，b 是 m / d。
inline int mobius_gcd_sum(const vector<int>& s, int n, int m)
{
  int ans = 0;
  mobius_blocks(n, m,
                [&](int l, int r, int a, int b) { ans += (s[r] - s[l - 1]) * a * b; });
  return ans;
}
#endif
