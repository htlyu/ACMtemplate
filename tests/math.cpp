#include "tests/test.hpp"
#include "algo/math/divisors.hpp"
#include "algo/math/exgcd.hpp"
#include "algo/math/positive_solutions.hpp"
#include "algo/math/crt.hpp"
#include "algo/math/sieve.hpp"
#include "algo/math/pollard_rho.hpp"
#include "algo/math/inverses.hpp"
#include "algo/misc/int128.hpp"

void test()
{
  CHECK(to_decimal(numeric_limits<i128>::min()) ==
        "-170141183460469231731687303715884105728");
  CHECK(to_decimal(numeric_limits<i128>::max()) ==
        "170141183460469231731687303715884105727");
  CHECK(to_decimal(0) == "0");
  CHECK(exgcd(-1000000000, 0).gcd == 1000000000);
  CHECK(exgcd(-1000000000, -1).gcd == 1);
  CHECK(exgcd(0, 0).gcd == 0);
  CHECK(crt({})->modulus == 1);
  CHECK(crt({{8, -3}, {4, 1}})->residue == 5);
  CHECK(!crt({{3, 1}, {6, 0}}));
  CHECK(crt({{1000000000000, -1000000000001}})->residue == 1000000000000 - 1);
  CHECK(crt({{1000000000000, -1}, {1000000000000, -1}})->residue == 1000000000000 - 1);

  Sieve sieve(100000);
  CHECK(sieve.primes.size() == 9592);
  CHECK(sieve.factors(99991) == vector<int>{99991});
  CHECK(sieve.factors(1).empty() && sieve.factors(65536) == vector<int>(16, 2));
  CHECK(!crt({{1000000000000, 0}, {4, 1}}));
  auto bounds = positive_solutions(1000000000, 1, -1000000001);
  CHECK(bounds && bounds->count == 0 && bounds->min_x == 1 &&
        bounds->min_y == 1000000000 - 1);
  PollardRho rho(123456);
  CHECK(rho.factors(1).empty() && rho.divisors(1) == vector<int>{1});
  CHECK(rho.factors(4) == vector<int>({2, 2}));
  CHECK(rho.factors(1LL << 62) == vector<int>(62, 2));
  CHECK(!rho.is_prime(LLONG_MIN) && !rho.is_prime(-1) && !rho.is_prime(0));
  CHECK(rho.is_prime(2147483647));
  CHECK(rho.factors(3LL * 2147483647) == vector<int>({3, 2147483647}));
  CHECK(rho.factors(999999937LL * 998244353) == vector<int>({998244353, 999999937}));
  CHECK(rho.factors(999999937LL * 999999937) == vector<int>(2, 999999937));
  CHECK(inverses(0, 2) == vector<int>{0});
  CHECK(positive_solutions(1, 1, 1000000000000000000)->count == 1000000000000000000 - 1);
  CHECK(!positive_solutions(6, 9, 1));
  CHECK(positive_solutions(2, 3, 0)->count == 0);

  stress("divisors",
         [&](mt19937_64& rng)
         {
           int x = rnd(rng, 1, 100000);
           vector<int> expected, d;
           int t = x;
           for (int i = 2; i * i <= t; ++i)
             while (t % i == 0) expected.push_back(i), t /= i;
           if (t > 1) expected.push_back(t);
           for (int i = 1; i * i <= x; ++i)
             if (x % i == 0)
             {
               d.push_back(i);
               if (i * i != x) d.push_back(x / i);
             }
           ranges::sort(d);
           CHECK(sieve.factors(x) == expected);
           PollardRho local(rng());
           CHECK(local.is_prime(x) == (expected.size() == 1));
           CHECK(local.factors(x) == expected);
           auto a = sieve.divisors(x), b = local.divisors(x);
           ranges::sort(a);
           ranges::sort(b);
           CHECK(a == d && b == d);
         });

  stress("inverses",
         [&](mt19937_64& rng)
         {
           int p = sieve.primes[rnd(rng, 0, 500)];
           int n = rnd(rng, 0, p - 1);
           auto inv = inverses(n, p);
           for (int i = 1; i <= n; ++i)
             CHECK(inv[i] > 0 && inv[i] < p && i * inv[i] % p == 1);
         });

  stress("exgcd",
         [](mt19937_64& rng)
         {
           int x = rnd(rng, -1000000000, 1000000000);
           int y = rnd(rng, -1000000000, 1000000000);
           auto bezout = exgcd(x, y);
           CHECK(bezout.gcd == gcd(x, y));
           CHECK(bezout.x * x + bezout.y * y == bezout.gcd);
           int a = rnd(rng, 1, 15), b = rnd(rng, 1, 15), c = rnd(rng, -12, 160);
           auto ans = positive_solutions(a, b, c);
           CHECK(ans.has_value() == (c % gcd(a, b) == 0));
           if (!ans) return;
           int count = 0, min_x = 1, min_y = 1;
           while ((c - a * min_x) % b) ++min_x;
           while ((c - b * min_y) % a) ++min_y;
           for (int i = 1; a * i < c; ++i) count += (c - a * i) % b == 0;
           CHECK(ans->count == count && ans->min_x == min_x && ans->min_y == min_y);
           if (count)
           {
             CHECK(a * min_x + b * ans->max_y == c);
             CHECK(a * ans->max_x + b * min_y == c);
           }
         });

  stress("crt",
         [](mt19937_64& rng)
         {
           vector<pair<int, int>> eq;
           int period = 1, n = rnd(rng, 0, 6);
           for (int i = 0; i < n; ++i)
           {
             int m = rnd(rng, 1, 10);
             period = lcm(period, m);
             eq.emplace_back(m, rnd(rng, -50, 50));
           }
           int expected = -1;
           for (int x = 0; x < period; ++x)
           {
             bool ok = true;
             for (auto [m, b] : eq) ok &= (x - b) % m == 0;
             if (ok)
             {
               expected = x;
               break;
             }
           }
           auto ans = crt(eq);
           CHECK(ans.has_value() == (expected >= 0));
           if (ans) CHECK(ans->residue == expected && ans->modulus == period);
         });
}
