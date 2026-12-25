#ifndef ACM_MATH_MULTIPLICATIVE_SUM
#define ACM_MATH_MULTIPLICATIVE_SUM
// Min_25 筛：n 到 1e11 时，求积性函数 f 的前 n 项和，也能数质数。
// 要求 f(p) = c[0] + c[1] * p + c[2] * p * p + ...，最多到三次方。
struct MultiplicativeSum
{
  // 换题改模数，不必是质数，不超过 1.5e9。
  static const int mod = 1e9 + 7;
  // 只关心 n / i 这些位置。r 是根号 n，不超过 r 的位置 x 放在 [0][x]，
  // 更大的 n / i 放在 [1][i]。
  // cnt 是到这个位置为止的质数个数，pre 是这些质数的 f 之和。
  int n, r;
  vector<int> primes, cnt[2], pre[2];
  MultiplicativeSum(int n, vector<int> c) : n(n), r(sqrtl(n))
  {
    // 本轮的和，lo、hi 的位置同 [0]、[1]。
    vector<int> lo(r + 1), hi(r + 1);
    pre[0] = pre[1] = lo;
    // 每轮算质数的 k 次方和。一开始把 2 到 v 全当成质数。
    for (int k = 0; k < ssize(c); ++k)
    {
      // 2 到 v 的 k 次方和，就是 1 到 v 的和减去 1。
      // 公式：一次 ab/2，二次 abd/6，三次是 ab/2 的平方。
      // 取模后不能直接除，所以先约掉分母 2 和 3，再取模。
      auto power = [&](int v)
      {
        if (!k) return v - 1;
        int a = v, b = v + 1, d = 2 * v + 1;
        (a % 2 ? b : a) /= 2;
        if (k == 2)
        {
          if (a % 3 == 0) a /= 3;
          else if (b % 3 == 0) b /= 3;
          else d /= 3;
        }
        int s = a % mod * (b % mod) % mod;
        if (k == 2) s = d % mod * s % mod;
        if (k == 3) s = s * s % mod;
        return s - 1;
      };
      for (int i = 1; i <= r; ++i) lo[i] = power(i), hi[i] = power(n / i);
      for (int p = 2; p <= r; ++p)
      {
        // 比 p 小的质数都筛过了，个数在 p 处变多，p 就是质数。
        auto& num = k ? cnt[0] : lo;
        if (num[p] == num[p - 1]) continue;
        if (!k) primes.push_back(p);
        // pk 是 p 的 k 次方，t 是比 p 小的质数的 k 次方和。
        // 只有前 m 个 hi 要改，前 h 个除以 p 后仍在 hi 里，其余在 lo 里。
        int pk = 1, t = lo[p - 1], m = min(r, n / p / p), h = min(m, r / p);
        for (int j = 0; j < k; ++j) pk = pk * p % mod;
        // 去掉最小质因子是 p 的合数，它们是 p 乘上没有更小质因子的数。
        auto cut = [=](int& x, int y)
        {
          if (k) x = (x - pk * (y - t)) % mod;
          else x -= y - t;
        };
        // 位置从大到小改，用到的都是还没改过的值。
        // u 存成实数，因为实数除法比整数除法快。
        double u = n / p;
        for (int i = 1; i <= h; ++i) cut(hi[i], hi[i * p]);
        for (int i = h + 1; i <= m; ++i) cut(hi[i], lo[u / i]);
        // 除以 p 的商同为 q 的 v 一起改。
        for (int q = r / p; q >= p; --q)
          for (int v = min(r, q * p + p - 1); v >= q * p; --v) cut(lo[v], lo[q]);
      }
      if (!k) cnt[0] = lo, cnt[1] = hi;
      for (int i = 1; i <= r; ++i)
      {
        pre[0][i] = (pre[0][i] + lo[i] % mod * c[k]) % mod;
        pre[1][i] = (pre[1][i] + hi[i] % mod * c[k]) % mod;
      }
    }
  }
  // 不超过 x 的质数个数，不取模。x 必须是 n 除以某个数的商。
  int count(int x) const { return x <= r ? cnt[0][x] : cnt[1][n / x]; }
  // 不超过 x 的质数 p 的 f(p) 之和，x 的要求同上。
  int prime_sum(int x) const
  {
    return ((x <= r ? pre[0][x] : pre[1][n / x]) + mod) % mod;
  }
  // f(1) 加到 f(n)。f(p, e, q) 返回 q 处的函数值，q 是 p 的 e 次方。
  int sum(auto f) const
  {
    // 大多数时候只用到一次方和二次方，先算好。
    vector<array<int, 2>> val;
    for (int p : primes) val.push_back({f(p, 1, p), f(p, 2, p * p)});
    // 已选的质数幂乘起来是 t，x = n / t，后面只能选第 i 个起的质数。
    // 返回后面至少再选一个，且不只是单选一个质数时，函数值的和。
    auto dfs = [&](auto& self, int i, int t, int x) -> int
    {
      int res = 0;
      for (; i < ssize(primes) && primes[i] * primes[i] <= x; ++i)
      {
        int p = primes[i], q = p * p, s = t * p, y = x / p;
        auto [a, b] = val[i];
        // 现在选 p 的 e - 1 次方，a 是它的函数值，b 是 e 次方的函数值。
        // s 是乘上它以后的积，y = n / s，q 是 p 的 e 次方。
        for (int e = 2;; ++e)
        {
          // 后面接一个更大的质数，或者接更多。
          int w = (s <= r ? pre[1][s] : pre[0][y]) - pre[0][p];
          if (y > p * p) w += self(self, i + 1, s, y);
          // b 是把 p 的次数加一，到此为止。
          res += (a * w + b) % mod;
          y /= p, s *= p, q *= p;
          if (y < p) break;
          a = b, b = f(p, e + 1, q);
        }
      }
      return res % mod;
    };
    // 1、单个质数、其余的数。
    return ((1 + pre[1][1] + dfs(dfs, 0, 1, n)) % mod + mod) % mod;
  }
};
#endif
