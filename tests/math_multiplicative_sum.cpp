#include "tests/test.hpp"
#include "algo/math/multiplicative_sum.hpp"

void test()
{
  const int mod = MultiplicativeSum::mod;
  // 公开的大数结果：质数个数，以及 f(q) = q(q-1) 的样例。
  auto square = [&](int p, int e, int q)
  {
    q %= mod;
    return q * (q - 1) % mod;
  };
  MultiplicativeSum big(1000000000, {0, -1, 1});
  CHECK(big.count(1000000000) == 50847534 && big.sum(square) == 710164413);
  CHECK(MultiplicativeSum(10, {0, -1, 1}).sum(square) == 263);
  CHECK(MultiplicativeSum(10000000000, {1}).count(10000000000) == 455052511);
  MultiplicativeSum one(1, {5, 7});
  CHECK(one.count(1) == 0 && one.prime_sum(1) == 0 && one.sum(square) == 1);

  // 超过模数的 n，用公开的 phi 与 mu 前缀和核对。
  MultiplicativeSum ph(1000000000, {-1, 1}), mu(1000000000, {-1});
  CHECK(ph.sum([&](int p, int e, int q) { return (q - q / p) % mod; }) ==
        303963551173008414 % mod);
  CHECK(mu.sum([](int p, int e, int q) { return e == 1 ? -1 : 0; }) == mod - 222);

  // n 很大、结果有公式的函数：q 的 k 次方，以及约数和。
  auto check_large = [&](int n)
  {
    int x = n, y = n + 1, z = 2 * n + 1;
    (x % 2 ? y : x) /= 2;
    int two = (x % mod) * (y % mod) % mod;
    (x % 3 == 0 ? x : y % 3 == 0 ? y : z) /= 3;
    int three = (x % mod) * (y % mod) % mod * (z % mod) % mod;
    const int want[] = {n % mod, two, three, two * two % mod};
    for (int k = 0; k < 4; ++k)
    {
      vector<int> c(k + 1);
      c[k] = 1;
      auto power = [&](int p, int e, int q)
      {
        int res = 1;
        for (int i = 0; i < k; ++i) res = res * (q % mod) % mod;
        return res;
      };
      CHECK(MultiplicativeSum(n, c).sum(power) == want[k]);
    }
    int sigma = 0;
    for (int l = 1, r; l <= n; l = r + 1)
    {
      r = n / (n / l);
      int a = l + r, b = r - l + 1;
      (a % 2 ? b : a) /= 2;
      sigma = (sigma + (a % mod) * (b % mod) % mod * (n / l % mod)) % mod;
    }
    auto divisor_sum = [&](int p, int e, int q) { return (q * p - 1) / (p - 1) % mod; };
    CHECK(MultiplicativeSum(n, {1, 1}).sum(divisor_sum) == sigma);
  };
  for (int n : vector<int>{1000000006, 1000000007, 1000000008, 9999999999, 10000000000})
    check_large(n);

  stress("math_multiplicative_sum",
         [&](mt19937_64& rng)
         {
           if (rnd(rng, 0, 19) == 0) check_large(rnd(rng, 1, 100000000));
           // 一半取质数平方附近，检查边界。
           int n = rnd(rng, 1, 1LL << rnd(rng, 0, 11));
           if (rnd(rng, 0, 1))
           {
             const int p[] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41, 43};
             int x = p[rnd(rng, 0, 13)];
             n = x * x + rnd(rng, -1, 1);
           }
           // 质数处是随机多项式，更高次方处是随便定的值。
           vector<int> c(rnd(rng, 1, 4));
           for (int& x : c)
             x = rnd(rng, 0, 1) ? rnd(rng, -3, 3) : rnd(rng, 1 - mod, mod - 1);
           int salt = rnd(rng, 1, mod - 1);
           record_case(n, c, salt);
           auto f = [&](int p, int e, int q)
           {
             if (e > 1) return (q * 1000003 + e * 97) % mod * salt % mod;
             int res = 0, w = 1;
             for (int x : c) res = (res + x * w) % mod, w = w * p % mod;
             return res;
           };
           MultiplicativeSum s(n, c);
           vector<int> cnt(n + 1), pre(n + 1);
           int ans = 1;
           for (int x = 2; x <= n; ++x)
           {
             int v = 1, y = x, parts = 0, most = 0;
             for (int p = 2; y > 1; ++p)
             {
               int e = 0, q = 1;
               while (y % p == 0) y /= p, q *= p, ++e;
               if (e) v = v * f(p, e, q) % mod, ++parts, most = max(most, e);
             }
             bool prime = parts == 1 && most == 1;
             ans = (ans + v) % mod;
             cnt[x] = cnt[x - 1] + prime;
             pre[x] = (pre[x - 1] + prime * v) % mod;
           }
           CHECK(s.sum(f) == (ans + mod) % mod);
           for (int i = 1; i <= n; ++i)
           {
             CHECK(s.count(n / i) == cnt[n / i]);
             CHECK(s.prime_sum(n / i) == (pre[n / i] + mod) % mod);
           }
         });
}
