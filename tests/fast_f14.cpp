#include "tests/test.hpp"
#include "algo/math/inverses.hpp"

// 两份同名，优化版放进命名空间才能互相对拍。正常版要先包含。
namespace fast
{
#include "algo/math/inverses_fast.hpp"
} // namespace fast

void test()
{
  // 小质数把每个 n 都试一遍，两侧都会碰到 p/2 这个分界。
  for (int p : {2, 3, 5, 7, 11, 13, 101})
    for (int n = 0; n < p; ++n)
    {
      auto a = fast::inverses(n, p);
      CHECK(ssize(a) == n + 1 && a == inverses(n, p));
      for (int i = 1; i <= n; ++i) CHECK(a[i] > 0 && a[i] < p && i * a[i] % p == 1);
    }
  for (int p : {1000003, 998244353, 1999999973})
    CHECK(fast::inverses(1000002, p) == inverses(1000002, p));

  stress("fast_inverses",
         [](auto& rng)
         {
           int p = array{2,         3,         257,        1009,      7919,
                         998244353, 999999937, 1000000007, 1999999973}[rnd(rng, 0, 8)];
           int n = rnd(rng, 0, min(p - 1, 2000LL));
           // 一半情况贴着 p/2 或 p-1
           if (p < 10000 && rnd(rng, 0, 1))
             n = rnd(rng, 0, 1) ? p - 1 : p / 2 + rnd(rng, 0, p / 2);
           n = min(n, p - 1);
           record_case(n, p);
           CHECK(fast::inverses(n, p) == inverses(n, p));
         });
}
