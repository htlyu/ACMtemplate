#include "tests/test.hpp"
#include "algo/math/binomial.hpp"

void test()
{
  {
    // 只有 0 的表，以及最小的质数。
    Binomial b(0, 2), c(1, 2);
    CHECK(b.C(0, 0) == 1 && b.C(0, 1) == 0 && b.C(0, -1) == 0);
    CHECK(b.catalan(0) == 1 && b.balls(0, 0) == 1 && b.balls(3, 0) == 0);
    CHECK(c.C(1, 0) == 1 && c.C(1, 1) == 1 && c.A(1, 1) == 1 && c.A(1, 2) == 0);
    CHECK(b.derangements(0) == vector<int>{1});
    CHECK(b.derangements(5) == vector<int>({1, 0, 1, 0, 1, 0}));
  }
  {
    // 模数接近 2e9，中间乘积最大。
    const int p = 1999999973;
    Binomial b(100000, p);
    for (int i = 0; i <= 100000; ++i) CHECK(b.f[i] * b.g[i] % p == 1);
    CHECK(b.catalan(10) == 16796 && b.C(40, 20) == 137846528820 % p);
    CHECK(b.derangements(10)[10] == 1334961);
  }
  {
    // 表开到上限 n = p - 1。模 p 时 C(p-1,k) 是 1、-1 交替，(p-1)! 是 -1。
    const int p = 1009;
    Binomial b(p - 1, p);
    CHECK(b.f[p - 1] == p - 1 && b.g[p - 1] == p - 1 && b.g[0] == 1);
    for (int k = 0; k < p; ++k) CHECK(b.C(p - 1, k) == (k % 2 ? p - 1 : 1));
  }
  {
    // 错排按定义枚举排列。
    Binomial b(0, 998244353);
    auto d = b.derangements(8);
    for (int n = 0; n <= 8; ++n)
    {
      vector<int> a(n);
      iota(a.begin(), a.end(), 0);
      int s = 0;
      do
      {
        bool ok = true;
        for (int i = 0; i < n; ++i) ok &= a[i] != i;
        s += ok;
      } while (next_permutation(a.begin(), a.end()));
      CHECK(d[n] == s);
    }
  }
  stress("math_binomial",
         [](mt19937_64& rng)
         {
           const int primes[] = {2, 3, 5, 7, 11, 13, 31, 61, 1009, 998244353, 1000000007};
           int p = primes[rnd(rng, 0, 10)], n = min(p - 1, rnd(rng, 0, 60));
           record_case(n, p);
           Binomial b(n, p);
           // c：杨辉三角。way[i][j]：i 个左括号 j 个右括号的合法排法。
           // put[k][i]：i 个球放进 k 个盒子的放法。
           vector c(n + 1, vector<int>(n + 2)), way = c, put = c;
           for (int i = 0; i <= n; ++i)
           {
             c[i][0] = way[i][0] = 1;
             int a = 1;
             for (int j = 0; j <= n + 1; ++j)
             {
               if (i && j) c[i][j] = (c[i - 1][j - 1] + c[i - 1][j]) % p;
               CHECK(b.C(i, j) == c[i][j]);
               CHECK(b.A(i, j) == a);
               a = a * max(i - j, 0LL) % p;
             }
             for (int j = 1; j <= i; ++j)
               way[i][j] = ((j < i ? way[i - 1][j] : 0) + way[i][j - 1]) % p;
             for (int j = 0; i + j <= n; ++j) CHECK(b.ballot(i, j) == way[i][j]);
             if (2 * i <= n) CHECK(b.catalan(i) == way[i][i]);
           }
           put[0][0] = 1;
           for (int k = 0; k <= n; ++k)
             for (int i = 0; i + k <= n; ++i)
             {
               if (k) put[k][i] = (put[k - 1][i] + (i ? put[k][i - 1] : 0)) % p;
               CHECK(b.balls(i, k) == put[k][i]);
               // 每盒至少 1 个：先各放一个。球不够时应为 0。
               CHECK(b.balls(i - k, k) == (i < k ? 0 : put[k][i - k]));
             }
         });
}
