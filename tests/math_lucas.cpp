#include "tests/test.hpp"
#include "algo/math/lucas.hpp"

void test()
{
  {
    Lucas one(1), two(2);
    CHECK(one.C(5, 2) == 0 && one.C(0, 0) == 0);
    CHECK(two.C(0, 0) == 1 && two.C(1, 2) == 0 && two.C(1, -1) == 0);
    // 模 2 时，k 的二进制位全在 n 里才是 1。
    for (int n = 0; n < 64; ++n)
      for (int k = 0; k <= n; ++k) CHECK(two.C(n, k) == ((n & k) == k));
  }
  {
    // 约 1e7 的质数模数和 2 的大次幂，n 取到 1e18。C(n,2) 直接算。
    const int n = 1000000000000000000;
    for (int m : {10000019LL, 1LL << 22, 4782969LL, 999999LL})
    {
      Lucas l(m);
      CHECK(l.C(n, 0) == 1 && l.C(n, n) == 1 && l.C(n, n - 1) == n % m);
      CHECK(l.C(n, 2) == (n / 2 % m) * ((n - 1) % m) % m);
      CHECK(l.C(n, n + 1) == 0 && l.C(m, 1) == 0 && l.C(m - 1, 1) == m - 1);
    }
  }
  stress("math_lucas_small",
         [](mt19937_64& rng)
         {
           // 所有小模数，与杨辉三角整张对比。
           int m = rnd(rng, 1, 400), n = rnd(rng, 0, 60);
           record_case(n, m);
           Lucas l(m);
           vector<int> c(n + 2);
           c[0] = 1 % m;
           for (int i = 0; i <= n; ++i)
           {
             for (int j = 0; j <= n + 1; ++j) CHECK(l.C(i, j) == c[j]);
             for (int j = n + 1; j; --j) c[j] = (c[j] + c[j - 1]) % m;
           }
         });
  stress("math_lucas_cancel",
         [](mt19937_64& rng)
         {
           // n 很大、k 较小：分子 k 个数逐个与分母约分，再乘起来。
           const int mods[] = {4,    8,    9,    64,    128,   625,
                               1024, 2187, 5040, 30030, 65536, 99991};
           int m = rnd(rng, 0, 1) ? mods[rnd(rng, 0, 11)] : rnd(rng, 1, 3000);
           int n = rnd(rng, 0, 1LL << rnd(rng, 0, 59)), k = rnd(rng, 0, min(n, 40LL));
           record_case(n, k, m);
           vector<int> a;
           for (int i = 0; i < k; ++i) a.push_back(n - i);
           for (int i = 2; i <= k; ++i)
           {
             int d = i;
             for (int& x : a)
             {
               int g = gcd(x, d);
               x /= g, d /= g;
             }
             CHECK(d == 1);
           }
           int s = 1 % m;
           for (int x : a) s = x % m * s % m;
           Lucas l(m);
           CHECK(l.C(n, k) == s && l.C(n, n - k) == s);
         });
  stress("math_lucas_pascal",
         [](mt19937_64& rng)
         {
           // n、k 都很大：检查递推式。k 取 n 的部分二进制位，进位较少。
           int m = rnd(rng, 1, 3000), n = rnd(rng, 1, 1000000000000000000);
           int k = rnd(rng, 1, n);
           if (rnd(rng, 0, 1)) k = max(k & n, 1LL);
           record_case(n, k, m);
           Lucas l(m);
           CHECK(l.C(n, k) == (l.C(n - 1, k - 1) + l.C(n - 1, k)) % m);
           CHECK(l.C(n, k) == l.C(n, n - k));
         });
  stress("math_lucas_factor",
         [](mt19937_64& rng)
         {
           // n 中等、k 任意、模数较大：数出每个质数的次数再乘起来。
           int m = rnd(rng, 1, 1LL << rnd(rng, 0, 17)), n = rnd(rng, 0, 1500);
           int k = rnd(rng, 0, n);
           record_case(n, k, m);
           int s = 1 % m;
           for (int p = 2; p <= n; ++p)
           {
             bool prime = true;
             for (int d = 2; d * d <= p; ++d) prime &= p % d != 0;
             if (!prime) continue;
             int e = 0;
             for (int i = n - k + 1; i <= n; ++i)
               for (int x = i; x % p == 0; x /= p) ++e;
             for (int i = 1; i <= k; ++i)
               for (int x = i; x % p == 0; x /= p) --e;
             CHECK(e >= 0);
             while (e--) s = s * p % m;
           }
           CHECK(Lucas(m).C(n, k) == s);
         });
  stress("math_lucas_textbook",
         [](mt19937_64& rng)
         {
           // n、k 都很大：课本写法，逐个质数幂比较余数，不用表也不用合并。
           int m = rnd(rng, 1, 2000), n = rnd(rng, 0, 1LL << rnd(rng, 0, 59));
           int k = rnd(rng, 0, n);
           if (rnd(rng, 0, 1)) k &= n;
           record_case(n, k, m);
           int ans = Lucas(m).C(n, k);
           CHECK(0 <= ans && ans < m);
           for (int p = 2, rest = m; rest > 1; ++p)
           {
             int q = 1;
             while (rest % p == 0) rest /= p, q *= p;
             if (q == 1) continue;
             auto power = [&](int a, int b)
             {
               int r = 1;
               for (; b; b /= 2, a = a * a % q)
                 if (b & 1) r = r * a % q;
               return r;
             };
             // 返回 x! 去掉所有因子 p 后的余数，e 加上 sign 乘去掉的个数。
             int e = 0;
             auto part = [&](int x, int sign)
             {
               int r = 1;
               for (; x; x /= p, e += sign * x)
               {
                 int all = 1, tail = 1;
                 for (int i = 1; i < q; ++i)
                 {
                   if (i % p == 0) continue;
                   all = all * i % q;
                   if (i <= x % q) tail = tail * i % q;
                 }
                 r = r * power(all, x / q) % q * tail % q;
               }
               return r;
             };
             int down = part(k, -1) * part(n - k, -1) % q;
             // 与 q 互质的数的 q - q / p - 1 次方就是它的逆元。
             int s = part(n, 1) * power(down, q - q / p - 1) % q;
             CHECK(ans % q == s * power(p, e) % q);
           }
         });
}
