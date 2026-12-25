#ifndef ACM_MATH_DIVISORS
#define ACM_MATH_DIVISORS
// 由质因子列表生成全部约数，相同的质因子要挨在一起。
inline vector<int> divisors_from_factors(const vector<int>& factors)
{
  // p 是当前质数，e 是它已出现的次数。
  // 约数个数 cnt 是每个质数的（次数 + 1）相乘，先算好，一次开够。
  // 同一个质数的次数从 e - 1 变成 e，它贡献的那一项就从 e 变成 e + 1。
  int cnt = 1, p = 0, e = 0;
  for (int x : factors)
  {
    if (x != p) p = x, e = 0;
    ++e;
    cnt = cnt / e * (e + 1);
  }
  vector<int> d{1};
  d.reserve(cnt);
  // b 是第一次遇到当前质数时已有的约数个数。
  int b = 0;
  p = 0;
  for (int x : factors)
  {
    int n = d.size();
    if (x != p) p = x, b = n;
    // 最近 b 个约数各乘一次 x，得到 b 个新约数。
    for (int j = n; j < n + b; ++j) d.push_back(d[j - b] * x);
  }
  return d;
}
#endif

#ifndef ACM_MATH_SIEVE
#define ACM_MATH_SIEVE
// 线性筛：求 n 以内的质数，以及每个数的最小质因子。
struct Sieve
{
  // min_prime[x] 是 x 的最小质因子，primes 从小到大存质数。
  // 用 32 位存，省内存。
  vector<int32_t> min_prime, primes;
  explicit Sieve(int n) : min_prime(n + 1)
  {
    for (int x = 2; x <= n; ++x)
    {
      // 轮到 x 时还没被填过，说明 x 是质数。
      // 换题改这里：在大括号里填质数 x 的函数值。
      if (!min_prime[x])
      {
        min_prime[x] = x;
        primes.push_back(x);
      }
      // 用 x 乘不超过其最小质因子的质数，这样每个合数只填一次。
      for (int p : primes)
      {
        if (x * p > n) break;
        // 换题改这里：在 break 之前由 x 推出 x * p 的函数值。
        min_prime[x * p] = p;
        if (p == min_prime[x]) break;
      }
    }
  }
  // 不断除以最小质因子，除到 1 为止。
  // 质因子不会超过 32 个，先留够位置，避免反复扩容。
  vector<int> factors(int x) const
  {
    vector<int> f;
    f.reserve(32);
    for (; x > 1; x /= min_prime[x]) f.push_back(min_prime[x]);
    return f;
  }
  vector<int> divisors(int x) const { return divisors_from_factors(factors(x)); }
};
#endif

#ifndef ACM_MATH_DIRICHLET_SIEVE
#define ACM_MATH_DIRICHLET_SIEVE
// 杜教筛：n 有几十亿时，求 mu 和 phi 的前 n 项和。
struct DirichletSieve
{
  // B 以内的前缀和先筛好，small[x] 是 mu 的前 x 项和。
  // 更大的只会用到 n / k 这些位置，big[k] 是 mu 的前 n / k 项和。
  // small 用 32 位存，省内存也更快。
  int n, B;
  vector<int32_t> small;
  vector<int> big;
  // N 是要问的最大的 n，建好后可以直接问 N。
  explicit DirichletSieve(int N) : B(pow(N, 2.0 / 3) + 1), small(B + 1)
  {
    Sieve s(B);
    // 先让 small[x] 存 mu(x) 本身，全部算完再累加成前缀和。
    small[1] = 1;
    for (int x = 2; x <= B; ++x)
    {
      // 换题改这里：由 x / p 的函数值推出 x 的函数值，p 是 x 的最小质因子。
      int p = s.min_prime[x], y = x / p;
      small[x] = s.min_prime[y] == p ? 0 : -small[y];
    }
    for (int x = 1; x <= B; ++x) small[x] += small[x - 1];
    init(N);
  }
  // 换一个 n，不超过建表时的 N。
  void init(int m)
  {
    n = m;
    big.assign(n / B + 1, 0);
    // k 从大到小，n / k 从小到大，用到的值都已经算好。
    for (int k = n / B; k; --k)
    {
      int x = n / k, r = sqrtl(x);
      // 换题改这里：1 是右边的前 x 项和，见说明。
      int s = 1 - x + r * small[r];
      for (int i = 2; i <= r; ++i)
      {
        // y 不大就查 small，否则 y 等于 n / (k * i)，查 big。
        int y = x / i;
        s -= (y <= B ? small[y] : big[k * i]) + y * (small[i] - small[i - 1]);
      }
      big[k] = s;
    }
  }
  // mu(1) 加到 mu(x)，x 必须是 n 除以某个数的商。
  int mu(int x) const { return x <= B ? small[x] : big[n / x]; }
  // phi(1) 加到 phi(x)，x 的要求同上。
  int phi(int x) const
  {
    int s = 0;
    // l 到 r 这些数除 x 的商都是 y，一起算。
    for (int l = 1, r; l <= x; l = r + 1)
    {
      int y = x / l;
      r = x / y;
      s += (mu(r) - mu(l - 1)) * (y * (y + 1) / 2);
    }
    return s;
  }
};
#endif
