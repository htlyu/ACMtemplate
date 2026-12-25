#ifndef ACM_MATH_BINOMIAL
#define ACM_MATH_BINOMIAL
// 预处理阶乘，之后每次求组合数只要两次乘法。p 是质数，n < p。
struct Binomial
{
  // f[i] 是 i 的阶乘，g[i] 是 f[i] 的逆元，也就是模 p 时的 1 / i!。
  int p;
  vector<int> f, g;
  Binomial(int n, int p) : p(p), f(n + 1, 1), g(n + 1, 1)
  {
    for (int i = 1; i <= n; ++i) f[i] = f[i - 1] * i % p;
    // 用快速幂求 n! 的 p-2 次方，它就是 n! 的逆元。
    for (int x = f[n], k = p - 2; k; k /= 2, x = x * x % p)
      if (k & 1) g[n] = g[n] * x % p;
    // 1 / (i-1)! 等于 1 / i! 再乘 i，所以倒着推，不用再求逆元。
    for (int i = n; i; --i) g[i - 1] = g[i] * i % p;
  }

  // 从 n 个不同的东西里选 k 个，C 不管顺序，A 还要排成一列。
  int C(int n, int k) const
  {
    return k < 0 || k > n ? 0 : f[n] * g[k] % p * g[n - k] % p;
  }
  int A(int n, int k) const { return k < 0 || k > n ? 0 : f[n] * g[n - k] % p; }
  // n 个相同的球放进 k 个不同的盒子，可以有空盒。没有盒子时只能放 0 个球。
  int balls(int n, int k) const { return k ? C(n + k - 1, n) : n == 0; }
  // a 个左括号和 b 个右括号排成一列，任何前缀里右括号都不比左括号多。
  int ballot(int a, int b) const
  {
    return b > a ? 0 : (C(a + b, b) - C(a + b, b - 1) + p) % p;
  }
  // 第 n 个卡特兰数，也就是 n 对括号的合法排法。
  int catalan(int n) const { return ballot(n, n); }
  // d[i]：i 个人都拿到别人的帽子，有几种拿法。它等于 i * d[i-1] ± 1，
  // i 是偶数加 1，是奇数减 1。
  vector<int> derangements(int n) const
  {
    vector<int> d(n + 1, 1);
    for (int i = 1; i <= n; ++i) d[i] = (d[i - 1] * i + (i & 1 ? p - 1 : 1)) % p;
    return d;
  }
};
#endif
