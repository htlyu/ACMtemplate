#include "tests/test.hpp"
#include "algo/math/dirichlet_sieve.hpp"

void test()
{
  // 按定义算出每个数的值。mu 用约数和等于 0 反推，phi 用约数和等于自己反推。
  const int m = 20000;
  vector<int> mu(m + 1), phi(m + 1);
  mu[1] = 1;
  iota(phi.begin(), phi.end(), 0);
  for (int i = 1; i <= m; ++i)
    for (int j = 2 * i; j <= m; j += i) mu[j] -= mu[i], phi[j] -= phi[i];
  for (int i = 1; i <= m; ++i) mu[i] += mu[i - 1], phi[i] += phi[i - 1];

  for (int n = 1; n <= 300; ++n)
  {
    DirichletSieve s(n);
    for (int k = 1; k <= n; ++k)
    {
      CHECK(s.mu(n / k) == mu[n / k]);
      CHECK(s.phi(n / k) == phi[n / k]);
    }
  }
  // 公开的大数结果。
  DirichletSieve big(3000000000);
  // n 最大时的值另外用 Min_25 筛和恒等式核对过，也检查 64 位没有溢出。
  CHECK(big.mu(3000000000) == 7452 && big.phi(3000000000) == 2735671958790395608);
  big.init(1000000000);
  CHECK(big.mu(1000000000) == -222 && big.phi(1000000000) == 303963551173008414);
  big.init(100000000);
  CHECK(big.mu(100000000) == 1928 && big.phi(100000000) == 3039635516365908);
  big.init(1);
  CHECK(big.mu(1) == 1 && big.phi(1) == 1);

  stress("math_dirichlet_sieve",
         [&](mt19937_64& rng)
         {
           int N = rnd(rng, 1, 1LL << rnd(rng, 0, 14));
           DirichletSieve s(N);
           for (int q = 0; q < 4; ++q)
           {
             int n = q ? rnd(rng, 1, N) : N;
             if (q) s.init(n);
             record_case(N, n);
             for (int l = 1; l <= n; l = n / (n / l) + 1)
             {
               CHECK(s.mu(n / l) == mu[n / l]);
               if (l < 20) CHECK(s.phi(n / l) == phi[n / l]);
             }
           }
         });
}
