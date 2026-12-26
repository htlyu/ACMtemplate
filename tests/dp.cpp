#include "tests/test.hpp"
#include "algo/dp/knapsack.hpp"
#include "algo/dp/knapsack_relax.hpp"
#include "algo/dp/knapsack_group.hpp"
#include "algo/dp/knapsack_bounded.hpp"
#include "algo/dp/partition_cost.hpp"
#include "algo/data_structure/range_knapsack.hpp"
#include "algo/dp/submask.hpp"

void test()
{
  // 禁用组不能和负费用相加，否则 inf 会被减小。
  CHECK(min_partition_cost({0, -1, inf, inf}) == inf);
  CHECK(min_partition_cost({0, inf, -1, inf, 0, inf, inf, inf}) == inf);
  const int H = 1e9, L = -inf;
  for (int n : {1023, 1024, 1025, 2047, 2048, 2049, 4099})
  {
    vector<int> d(n, L);
    d[0] = 0;
    knapsack_group(d, {{0, 4}, {0, 8}, {1, 6}, {1024, 17}, {H, 1}});
    for (int i = 0; i < n; i++)
      CHECK(d[i] == (i == 0 ? 8 : i == 1 ? 6 : i == 1024 ? 17 : L));
  }
  vector<int> wide{1};
  knapsack_01(wide, 0, -H);
  CHECK(wide.front() == 1);
  vector<int> turn{L, H, L, 0, 0};
  knapsack_bounded(turn, 1, -H - 1, 2);
  CHECK(turn == vector<int>({L, H, -1, 0, 0}));
  const int big = 1000000000;
  CHECK(min_partition_cost({big}) == 0);
  CHECK(min_partition_cost({0, big, -big - 1, big}) == -1);
  CHECK(min_partition_cost({0, big / 2, big / 2, big / 2, -big, big, big, big}) ==
        big / 2 - big);
  CHECK(min_partition_cost({0, -1, -1, 4, -1, 4, 4, 4}) == -3);
  CHECK(min_partition_cost({-big, big, big, big, big, big, big, big}) == big);
  CHECK(min_partition_cost({0, -big, -big, big, -big, big, big, big}) == -3 * big);
  CHECK(min_partition_cost({0, inf, inf, inf, 5, inf, 7, inf}) == inf);
  CHECK(min_partition_cost({0, 3, inf, inf, inf, inf, 4, inf}) == 7);
  vector<int> negative(4);
  knapsack_bounded(negative, 1, -H, 3);
  CHECK(negative[3] == 0);
  CHECK(min_partition_cost({0, big, 4, 0}) == 0);
  CHECK(min_partition_cost({0, -big, -2, 0}) == -big - 2);
  vector<int> cap(7);
  knapsack_bounded(cap, 2, 5, H);
  CHECK(cap[6] == 15);
  vector<int> zero(1);
  knapsack_group(zero, {{0, 4}, {0, 8}});
  CHECK(zero[0] == 8);
  CHECK(range_knapsack({{0, 0}}, {}).empty());
  // 单点的巨大容量不必开表，零体积的物品在容量为零时也能选。
  CHECK(
      range_knapsack({{}, {0, 3}, {4, -1}}, {{1, 1, 1000000000}, {2, 2, 4}, {1, 2, 0}}) ==
      vector<int>({3, 0, 3}));
  {
    const int A = 1e9;
    vector<pair<int, int>> a = {{},     {1, A}, {1, A}, {1, 0},
                                {1, 0}, {1, 0}, {1, A}, {1, A}};
    CHECK(range_knapsack(a, {{1, 4, 1}, {4, 7, 1}, {4, 4, 3}}) == vector<int>({A, A, 0}));
    a = {{}, {0, A - 4}, {0, -A}, {1000, 4}, {0, 7}};
    CHECK(range_knapsack(a, {{1, 3, 1000}, {1, 3, 0}, {2, 4, 1000}, {2, 4, 0}}) ==
          vector<int>({A, A - 4, 11, 7}));
    a = {{}, {}, {}, {1024, 2}, {1024, 3}, {512, 2}, {}, {}};
    CHECK(range_knapsack(a, {{4, 5, 1024}, {3, 5, 1024}, {4, 6, 0}}) ==
          vector<int>({3, 3, 0}));
  }

  stress("knapsack",
         [](mt19937_64& rng)
         {
           int m = rnd(rng, 0, 15), n = rnd(rng, 1, 12);
           vector<int> dp(m + 1, (rng() & 1) ? -inf : 0);
           dp[0] = 0;
           for (int i = 0; i < n; ++i)
           {
             int v = rnd(rng, 1, 6), w = rnd(rng, -8, 10), s = rnd(rng, 0, 10);
             auto ref = dp;
             auto insert = [&](int size, int value)
             {
               for (int j = 0; j + size <= m; ++j)
                 if (dp[j] != -inf) ref[j + size] = max(ref[j + size], dp[j] + value);
             };
             // 直接枚举件数或组内选项，始终从上一层转移。
             vector<pair<int, int>> group;
             int type = rng() % 4;
             record_case(m, type, v, w, s);
             if (type < 3)
             {
               int limit = type == 0 ? 1 : type == 1 ? m : s;
               for (int j = 1; j <= limit; ++j) insert(j * v, j * w);
               if (!type) knapsack_01(dp, v, w);
               if (type == 1) knapsack_unbounded(dp, v, w);
               if (type == 2) knapsack_bounded(dp, v, w, s);
             }
             else
             {
               for (int j = 0; j < s; ++j)
               {
                 int x = rnd(rng, 0, 8), y = rnd(rng, -10, 10);
                 group.emplace_back(x, y);
                 insert(x, y);
               }
               knapsack_group(dp, group);
             }
             CHECK(dp == ref);
           }
         });

  stress("range_knapsack",
         [](mt19937_64& rng)
         {
           int n = rnd(rng, 1, 10);
           vector<pair<int, int>> a(n + 1);
           for (auto& [x, y] : a) x = rnd(rng, 0, 6), y = rnd(rng, -10, 10);
           vector<array<int, 3>> queries;
           vector<int> ans;
           for (int t = 0; t < 20; ++t)
           {
             int l = rnd(rng, 1, n), r = rnd(rng, l, n), m = rnd(rng, 0, 12);
             queries.push_back({l, r, m});
             int best = 0;
             for (int s = 0; s < (1LL << (r - l + 1)); ++s)
             {
               int v = 0, w = 0;
               for (int i = l; i <= r; ++i)
                 if (s >> (i - l) & 1) v += a[i].first, w += a[i].second;
               if (v <= m) best = max(best, w);
             }
             ans.push_back(best);
           }
           CHECK(range_knapsack(a, queries) == ans);
         });

  vector<u64> bits;
  for_each_submask((1ULL << 63) | 1, [&](u64 x) { bits.push_back(x); });
  CHECK(bits == vector<u64>({(1ULL << 63) | 1, 1ULL << 63, 1, 0}));
  stress("subset_partition",
         [](mt19937_64& rng)
         {
           int n = rnd(rng, 0, 7);
           vector<int> cost(1LL << n), group(n);
           for (int& x : cost) x = rnd(rng, -5, 7);
           int best = LLONG_MAX;
           auto dfs = [&](auto&& self, int i, int used) -> void
           {
             if (i == n)
             {
               int sum = 0;
               for (int j = 0; j < used; ++j) sum += cost[group[j]];
               best = min(best, sum);
               return;
             }
             for (int j = 0; j <= used; ++j)
             {
               group[j] |= 1LL << i;
               self(self, i + 1, max(used, j + 1));
               group[j] ^= 1LL << i;
             }
           };
           dfs(dfs, 0, 0);
           CHECK(min_partition_cost(cost) == best);
         });
}
