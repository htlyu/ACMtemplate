#ifndef ACM_MATH_DIVISORS_FAST
#define ACM_MATH_DIVISORS_FAST
namespace fast
{
// 由质因子列表生成全部约数，相同的质因子要挨在一起。
inline vector<int> divisors_from_factors(const vector<int>& factors)
{
  // d 为空指针时只数个数，否则把约数填进 d。
  auto fill = [&](int* d)
  {
    // n 是已有约数个数，p 是当前质数，
    // b 是第一次遇到 p 时已有的约数个数。
    int n = 1, b = 0, p = 0;
    for (int x : factors)
    {
      if (x != p) p = x, b = n;
      if (d)
        // 最近 b 个约数各乘一次 x，得到 b 个新约数。
        for (int j = n; j < n + b; ++j) d[j] = d[j - b] * x;
      n += b;
    }
    return n;
  };
  vector<int> d(fill(nullptr));
  d[0] = 1;
  fill(d.data());
  return d;
}
} // namespace fast
#endif

#ifndef ACM_MATH_SIEVE_FAST
#define ACM_MATH_SIEVE_FAST
namespace fast
{
// 线性筛：求 n 以内的质数，以及每个数的最小质因子。
struct Sieve
{
  // min_prime[x] 是 x 的最小质因子，primes 从小到大存质数。
  // 用 32 位存，省内存也更快。
  vector<int32_t> min_prime, primes;
  explicit Sieve(int n) : min_prime(n + 1)
  {
    if (n >= 2) primes.push_back(2);
    // 偶数的最小质因子都是 2，先填好，后面只看奇数。
    for (int i = 2; i <= n; i += 2) min_prime[i] = 2;
    for (int x = 3; x <= n; x += 2)
    {
      // 轮到 x 时还没被填过，说明 x 是质数。
      if (!min_prime[x])
      {
        min_prime[x] = x;
        primes.push_back(x);
      }
      // 最小的奇质数是 3，x * 3 已超过 n 就不用往下乘。
      if (x > n / 3) continue;
      // 用 x 乘不超过其最小质因子的奇质数，primes[0] 是 2，跳过。
      for (int i = 1;; ++i)
      {
        int p = primes[i];
        if (p > n / x) break;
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
} // namespace fast
#endif
