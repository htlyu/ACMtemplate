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

#ifndef ACM_MATH_POLLARD_RHO
#define ACM_MATH_POLLARD_RHO
// 判断大整数是否为质数，并分解质因数。n 可以到 1e18 级别。
struct PollardRho
{
  mt19937_64 rng;
  explicit PollardRho(u64 seed = chrono::steady_clock::now().time_since_epoch().count())
      : rng(seed)
  {
  }

  // 快速幂：x 的 k 次方对 mod 取余。
  // mod 可到 1e18，两数相乘约 1e36，超过 long long，所以用 i128。
  static int power(i128 x, int k, int mod)
  {
    int ans = 1;
    while (k)
    {
      if (k & 1) ans = ans * x % mod;
      x = x * x % mod;
      k >>= 1;
    }
    return ans;
  }

  // Miller–Rabin 判素。这 7 个底数足以判准所有 64 位整数。
  static bool is_prime(int n)
  {
    if (n == 2) return true;
    if (n < 2 || n % 2 == 0) return false;
    constexpr int bases[] = {2, 325, 9375, 28178, 450775, 9780504, 1795265022};
    // 把 n-1 写成 d 乘 2 的 k 次方，d 是奇数。
    int d = n - 1, k = 0;
    while (d % 2 == 0) d /= 2, ++k;
    for (int a : bases)
    {
      if (a % n == 0) continue;
      // n 是质数时，a 的 d 次方要么是 1，
      // 要么在反复平方的途中出现 n-1。都没有就是合数。
      int x = power(a, d, n);
      if (x == 1 || x == n - 1) continue;
      // x 可到 1e18，平方会超过 long long，先转 i128。
      for (int j = 1; j < k && x != n - 1; ++j) x = (i128)x * x % n;
      if (x != n - 1) return false;
    }
    return true;
  }

  // 把 n 的质因子加进 result，次序不定。
  void split(int n, vector<int>& result)
  {
    if (n == 1) return;
    if (is_prime(n))
    {
      result.push_back(n);
      return;
    }
    // divisor 返回 n 本身表示这次没找到，换随机数重试。
    int d = n;
    while (d == n) d = divisor(n);
    split(d, result);
    split(n / d, result);
  }
  // 返回从小到大的质因子，重复的也保留。
  vector<int> factors(int n)
  {
    vector<int> result;
    split(n, result);
    ranges::sort(result);
    return result;
  }
  vector<int> divisors(int n) { return divisors_from_factors(factors(n)); }

  // 给合数 n 找一个大于 1 的因子，失败时返回 n。
  int divisor(int n)
  {
    if (n % 2 == 0) return 2;
    int c = uniform_int_distribution<int>(1, n - 1)(rng);
    int x = 0;
    for (int k = 1;; k *= 2)
    {
      // 本轮走 k 步，每步都和起点 y 比较。s 累乘这些差。
      int y = x, s = 1;
      for (int i = 1; i <= k; ++i)
      {
        // x 和 s 都可到 1e18，相乘会超过 long long，先转 i128。
        x = ((i128)x * x + c) % n;
        s = (i128)s * abs(x - y) % n;
        // gcd 较慢，攒够 127 个差或本轮走完才求一次。
        if (i % 127 == 0 || i == k)
        {
          int d = gcd(s, n);
          if (d > 1) return d;
        }
      }
    }
  }
};
#endif

#ifndef ACM_MATH_PRIMITIVE_ROOT
#define ACM_MATH_PRIMITIVE_ROOT
// 固定模数 m，求每个数的阶，以及 m 的最小原根。
struct ModOrder
{
  // phi 是 1 到 m 中与 m 互质的数的个数，primes 是 phi 的不同质因子。
  int m, phi;
  vector<int> primes;
  bool has_root;
  explicit ModOrder(int m) : m(m), phi(m)
  {
    // 返回 x 的不同质因子，从小到大。
    PollardRho rho;
    auto split = [&](int x)
    {
      auto f = rho.factors(x);
      f.erase(unique(f.begin(), f.end()), f.end());
      return f;
    };
    auto f = split(m);
    for (int p : f) phi = phi / p * (p - 1);
    primes = split(phi);
    // 有原根的只有 1、2、4，以及奇质数的若干次方和它的 2 倍。
    // 也就是 4 不整除 m，并且最多一个奇质因子，另加特例 4。
    // odd 是奇质因子的个数。
    int odd = f.size() - (m % 2 == 0);
    has_root = m == 4 || (m % 4 && odd <= 1);
  }

  // 返回最小的正整数 d，使 a 的 d 次方除以 m 余 1。
  // a 与 m 不互质时没有阶，返回 0。
  int order(int a) const
  {
    if (gcd(a, m) != 1) return 0;
    auto power = [&](int x, int k)
    {
      int r = 1;
      for (x %= m; k; k >>= 1, x = x * x % m)
        if (k & 1) r = r * x % m;
      return r;
    };
    // 阶一定整除 phi。对每个 p，先把 d 里的 p 除光，
    // 再一个一个乘回来，直到 a 的 d 次方重新变成 1。
    int d = phi;
    for (int p : primes)
    {
      while (d % p == 0) d /= p;
      for (int x = power(a, d); x != 1; x = power(x, p)) d *= p;
    }
    return d;
  }

  // 返回最小的正原根，没有原根返回 0。阶等于 phi 的数就是原根。
  int root() const
  {
    if (!has_root) return 0;
    int g = 1;
    while (order(g) != phi) ++g;
    return g;
  }
};
#endif
