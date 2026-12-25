#include "tests/test.hpp"
#include "algo/math/square_root_mod.hpp"

void test()
{
  // 小质数全部核对：逐个试 x，第一个满足的就是答案
  for (int p = 2; p < 1000; ++p)
  {
    bool prime = true;
    for (int i = 2; i * i <= p; ++i) prime &= p % i != 0;
    if (!prime) continue;
    vector<int> want(p, -1);
    for (int x = p - 1; x >= 0; --x) want[x * x % p] = x;
    for (int a = 0; a < p; ++a)
    {
      testing::details.str("");
      record_case(a, p);
      CHECK(square_root_mod(a, p) == want[a]);
    }
  }
  // p-1 含很多个 2 的质数、除以 4 余 3 的质数、接近上限的质数
  const vector<int> primes{65537,      998244353,  1000000007, 1000000009,
                           1004535809, 1999999973, 2013265921, 2147483647};
  for (int p : primes)
  {
    CHECK(square_root_mod(0, p) == 0 && square_root_mod(1, p) == 1);
    CHECK(square_root_mod(4, p) == 2);
    CHECK((square_root_mod(p - 1, p) == -1) == (p % 4 == 3));
  }
  stress("math_square_root_mod",
         [&](mt19937_64& rng)
         {
           int p = primes[rnd(rng, 0, ssize(primes) - 1)];
           // 由已知的根造出有解的 a
           int x = rnd(rng, 0, rnd(rng, 0, 1) ? 50 : p - 1), a = x * x % p;
           record_case(a, p);
           CHECK(square_root_mod(a, p) == min(x, (p - x) % p));
           // 随便给 a，用欧拉判别法独立判断有没有解
           a = rnd(rng, 1, p - 1);
           record_case(a, p);
           int e = 1;
           for (int k = p / 2, y = a; k; k /= 2, y = y * y % p)
             if (k % 2) e = e * y % p;
           int r = square_root_mod(a, p);
           if (e == 1) CHECK(1 <= r && r <= p / 2 && r * r % p == a);
           else CHECK(r == -1);
         });
}
