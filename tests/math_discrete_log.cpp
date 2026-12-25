#include "tests/test.hpp"
#include "algo/math/primitive_root.hpp"
#include "algo/math/discrete_log.hpp"

void test()
{
  // m 不超过 60 时把所有 a、b 查一遍，包括 0 的 0 次方算 1。
  for (int m = 1; m <= 60; ++m)
    for (int a = 0; a < m; ++a)
    {
      vector<int> ans(m, -1);
      for (int x = 0, y = 1 % m; x <= m; ++x, y = y * a % m)
        if (ans[y] < 0) ans[y] = x;
      for (int b = 0; b < m; ++b) CHECK(discrete_log(a, b, m) == ans[b]);
    }
  CHECK(discrete_log(2, 0, 1LL << 30) == 30);
  CHECK(discrete_log(2, 3, 1LL << 30) == -1);
  CHECK(discrete_log(1, 2, 2000000000) == -1);
  CHECK(discrete_log(3, 998244352, 998244353) == 998244352 / 2);
  // 底数的幂一直重复，而且 b 与 1 落在同一个桶里。小步表若把重复值全放进去，
  // 每个大步都要走完整条链，单次要几秒。
  for (int k = 0; k < 5; ++k)
  {
    CHECK(discrete_log(1, 121394, 2000000000) == -1);
    CHECK(discrete_log(1999999999, 121394, 2000000000) == -1);
  }
  // 要求 x ≥ 1 而 b 余 1 时，答案就是阶，阶为 0 表示无解。
  for (int m = 1; m <= 60; ++m)
    for (int a = 0; a < m; ++a)
    {
      int x = 1, y = a % m;
      while (x <= m && y != 1 % m) y = y * a % m, ++x;
      CHECK(ModOrder(m).order(a) == (x <= m ? x : 0));
    }

  stress("math_discrete_log_small",
         [](mt19937_64& rng)
         {
           // 模数到几千，答案会超过 32，走到查表那一段。
           int m = rnd(rng, 1, 4000), a = rnd(rng, 0, 5000);
           vector<int> ans(m, -1);
           for (int x = 0, y = 1 % m; x <= m; ++x, y = y * a % m)
             if (ans[y] < 0) ans[y] = x;
           for (int q = 0; q < 50; ++q)
           {
             int b = rnd(rng, 0, m - 1);
             CHECK(discrete_log(a, b, m) == ans[b]);
           }
         });

  stress("math_discrete_log_large",
         [](mt19937_64& rng)
         {
           int m = rnd(rng, 1, 2000000000);
           // 一半的模数带上很多个 2 和 3，与底数不互质。
           if (rnd(rng, 0, 1))
           {
             int k = rnd(rng, 0, 20);
             m = 1LL << k;
             while (m < 600000000) m *= rnd(rng, 2, 3);
           }
           int a = rnd(rng, 1, m), k = rnd(rng, 0, 2000000000);
           auto power = [&](int x, int e)
           {
             int r = 1 % m;
             for (x %= m; e; e /= 2, x = x * x % m)
               if (e % 2) r = r * x % m;
             return r;
           };
           int b = power(a, k), x = discrete_log(a, b, m);
           CHECK(x >= 0 && x <= k && power(a, x) == b);
           // 互质时所有解相差阶的倍数，最小解一定小于阶。
           if (gcd(a, m) == 1) CHECK(x == k % ModOrder(m).order(a));
         });

  stress("math_discrete_log_cycle",
         [](mt19937_64& rng)
         {
           // 大模数 m = u * v。a 与 u 不互质，在模 v 下的阶不超过 2400，
           // 所以能把 a 的幂走完一圈，有解、无解、最小解都直接和暴力比。
           int p = rnd(rng, 2, 7), u = 1;
           for (int k = rnd(rng, 0, 9); k && u * p <= 1000; --k) u *= p;
           int v = rnd(rng, 1, 2000000000 / u);
           while (gcd(u, v) != 1) --v;
           int m = u * v, c = rnd(rng, 1, v);
           while (gcd(c, v) != 1) --c;
           int phi = ModOrder(v).phi, a = 1 % v;
           int e = phi / gcd(phi, 12 * rnd(rng, 1, 200));
           for (c %= v; e; e /= 2, c = c * c % v)
             if (e % 2) a = a * c % v;
           while (a % u != p % u) a += v;
           map<int, int> ans;
           vector<int> values;
           for (int x = 0, y = 1 % m; ans.emplace(y, x).second; ++x, y = y * a % m)
             values.push_back(y);
           record_case(a, m);
           for (int q = 0; q < 10; ++q)
           {
             int b = values[rnd(rng, 0, values.size() - 1)];
             if (q % 2) b = (b + v * rnd(rng, 0, u - 1)) % m;
             if (q % 3 == 2) b = rnd(rng, 0, m - 1);
             auto it = ans.find(b);
             CHECK(discrete_log(a, b, m) == (it == ans.end() ? -1 : it->second));
           }
         });

  stress("math_discrete_log_none",
         [](mt19937_64& rng)
         {
           // 质数模下，b 是 a 的某次方，等价于 b 的阶整除 a 的阶。
           const int p[] = {998244353, 1000000007, 1999999973, 65537, 2};
           int m = p[rnd(rng, 0, 4)], a = rnd(rng, 1, m - 1), b = rnd(rng, 1, m - 1);
           ModOrder t(m);
           CHECK((discrete_log(a, b, m) >= 0) == (t.order(a) % t.order(b) == 0));
         });
}
