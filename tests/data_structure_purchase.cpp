#include "tests/test.hpp"
#include "algo/data_structure/purchase_counts.hpp"
#include "algo/data_structure/ordered_treap.hpp"

void test()
{
  CHECK(purchases({}, {0, 7, 0}).empty());
  CHECK(purchases({9, 4, -1000000000}, {}) == vector<int>{0, 0, 0});
  CHECK(purchases({0, -1, 0, 1, 1000000000}, {7, 1000000000, 1, 0, 0}) ==
        vector<int>{0, 0, 2, 3, 3});
  vector<int> zero(200001), big(200001, 1000000000);
  auto cost = purchases(zero, zero);
  CHECK(cost[0] == 0);
  for (int i = 1; i <= 200000; ++i) CHECK(cost[i] == 200000);
  CHECK(purchases({0, 1, 2000000001}, big) == vector<int>{0, 0, 2});
  // 每层扣一次，之后 12 笔只差一元，低层还应能继续支付。
  // 取 56 层，费用总和约 8.4e18，仍在 long long 内。
  auto a = [](int k) { return 3 * ((1LL << k) - 1); };
  vector<int> prices(13, a(57)), amount(57);
  for (int k = 56; k; --k)
  {
    amount[k] = a(k);
    prices.push_back(a(k) - a(k - 1));
    prices.insert(prices.end(), 12, a(k - 1) + 1);
  }
  prices.insert(prices.end(), 63000, 1);
  auto ans = purchases(amount, prices);
  for (int i = 0; i <= 56; ++i) CHECK(ans[i] == i);
  stress("purchase_counts",
         [&](mt19937_64& rng)
         {
           int n = rnd(rng, 0, 46), m = rnd(rng, 0, 110);
           vector<int> x(n + 1), c(m + 1), count(n + 1);
           for (int& v : x)
             v = rnd(rng, 0, 4) ? rnd(rng, -4, 104) : rnd(rng, -1000000000, 1000000000);
           for (int& v : c)
             v = rnd(rng, 0, 4) ? rnd(rng, 0, 22) : rnd(rng, 0, 1000000000);
           record_case(x, c);
           auto result = purchases(x, c);
           OrderedTreap t(41);
           for (int i = 1; i <= n; ++i) t.insert(x[i]);
           for (int j = 1; j <= m; ++j)
           {
             t.subtract_ge(c[j]);
             for (int i = 1; i <= n; ++i)
               if (x[i] >= c[j]) x[i] -= c[j], ++count[i];
           }
           CHECK(result == count);
           CHECK(t.subtraction_counts() == count);
         });
}
