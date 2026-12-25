#include "tests/test.hpp"
#include "algo/math/primitive_root.hpp"

void test()
{
  // 逐个 m 用定义暴力，1 到 300 全查一遍。
  for (int m = 1; m <= 300; ++m)
  {
    ModOrder t(m);
    int phi = 0, root = 0;
    for (int a = 1; a <= m; ++a) phi += gcd(a, m) == 1;
    CHECK(t.phi == phi);
    for (int a = 1; a <= m; ++a)
    {
      int d = 0;
      if (gcd(a, m) == 1)
      {
        d = 1;
        for (int x = a % m; x != 1 % m; x = x * a % m) ++d;
      }
      CHECK(t.order(a) == d);
      if (!root && d == phi) root = a;
    }
    CHECK(t.root() == root);
  }
  CHECK(ModOrder(998244353).root() == 3);
  CHECK(ModOrder(1000000007).root() == 5);
  CHECK(ModOrder(1999999973).root() == 2);
  CHECK(ModOrder(1LL << 30).root() == 0);
  CHECK(ModOrder(1LL << 30).order(3) == 1LL << 28);
  // 3 的 19 次方，以及 3 的 18 次方的 2 倍。
  CHECK(ModOrder(1162261467).root() == 2);
  CHECK(ModOrder(774840978).root() == 5);

  stress("math_primitive_root",
         [](mt19937_64& rng)
         {
           int m = rnd(rng, 1, rnd(rng, 0, 1) ? 2000000000 : 3000);
           ModOrder t(m);
           auto power = [&](int x, int k)
           {
             int r = 1 % m;
             for (x %= m; k; k /= 2, x = x * x % m)
               if (k % 2) r = r * x % m;
             return r;
           };
           for (int q = 0; q < 10; ++q)
           {
             int a = rnd(rng, 1, m), d = t.order(a);
             if (gcd(a, m) != 1)
             {
               CHECK(d == 0);
               continue;
             }
             // d 次方是 1，而去掉任何一个质因子就不是 1，这样 d 才最小。
             CHECK(d > 0 && t.phi % d == 0 && power(a, d) == 1 % m);
             int r = d;
             for (int p = 2; p * p <= r; ++p)
             {
               if (r % p) continue;
               CHECK(power(a, d / p) != 1 % m);
               while (r % p == 0) r /= p;
             }
             if (r > 1) CHECK(power(a, d / r) != 1 % m);
           }
           if (int g = t.root()) CHECK(t.order(g) == t.phi);
         });

  stress("math_primitive_root_large",
         [](mt19937_64& rng)
         {
           // 一半用质数的若干次方或它的 2 倍，这些有原根，其余随机。
           int m = rnd(rng, 1, 2000000000);
           if (rnd(rng, 0, 1))
           {
             int p = rnd(rng, 2, rnd(rng, 0, 1) ? 50 : 1000000000);
             while (!PollardRho::is_prime(p)) --p;
             m = p;
             for (int k = rnd(rng, 0, 30); k && m * p <= 1000000000; --k) m *= p;
             if (rnd(rng, 0, 1)) m *= 2;
           }
           record_case(m);
           // 试除求质因子，不用模板里的分解。
           auto split = [](int x)
           {
             vector<int> f;
             for (int p = 2; p * p <= x; ++p)
             {
               if (x % p) continue;
               f.push_back(p);
               while (x % p == 0) x /= p;
             }
             if (x > 1) f.push_back(x);
             return f;
           };
           auto power = [&](int x, int k)
           {
             int r = 1 % m;
             for (x %= m; k; k /= 2, x = x * x % m)
               if (k % 2) r = r * x % m;
             return r;
           };
           ModOrder t(m);
           int phi = m;
           for (int p : split(m)) phi -= phi / p;
           auto primes = split(phi);
           CHECK(t.phi == phi && t.primes == primes);
           // g 是原根：与 m 互质，并且 phi 去掉任何一个质因子后都不余 1。
           auto good = [&](int g)
           {
             if (gcd(g, m) != 1) return false;
             for (int p : primes)
               if (power(g, phi / p) == 1 % m) return false;
             return true;
           };
           int g = t.root();
           CHECK(t.has_root == (g > 0));
           // 有原根时比它小的数都不是原根，没有时随机抽数也都不是。
           if (g) CHECK(good(g));
           for (int x = 1; x < g; ++x) CHECK(!good(x));
           for (int q = 0; !g && q < 30; ++q) CHECK(!good(rnd(rng, 1, m)));
         });
}
