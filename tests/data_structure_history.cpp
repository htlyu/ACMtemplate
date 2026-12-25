#include "tests/test.hpp"
#include "algo/data_structure/historical_sum.hpp"
#include "algo/data_structure/historical_max.hpp"
#include "algo/data_structure/suffix_cover_sums.hpp"

void test()
{
  HistoricalMax h({0, -3, 0, -9, 1});
  h.add(1, 4, 20);
  h.assign(1, 4, -8);
  h.add(1, 4, 25);
  h.assign(1, 4, -1000000000);
  CHECK(h.maximum(2, 3) == -1000000000);
  CHECK(h.historical_max(2, 2) == 20);
  CHECK(h.historical_max(3, 3) == 17);
  HistoricalSum t(3);
  t.add(1, 3, 1000000000);
  t.sample(1, 3, 2);
  CHECK(t.query(1, 2).second == 4000000000);
  CHECK(suffix_cover_sums({0}, {}).empty());

  stress("historical_max",
         [&](mt19937_64& rng)
         {
           int n = rnd(rng, 1, 60);
           record_case(n);
           vector<int> a(n + 1);
           for (int i = 1; i <= n; ++i) a[i] = rnd(rng, -1000, 1000);
           HistoricalMax tree(a);
           auto best = a;
           for (int t = 0; t < 150; ++t)
           {
             int l = rnd(rng, 1, n), r = rnd(rng, l, n);
             if (rng() % 3 == 0) l = 1, r = n;
             int op = rnd(rng, 0, 4), v = rnd(rng, -1000, 1000);
             if (op < 4)
             {
               if (op < 2) tree.add(l, r, v);
               else tree.assign(l, r, v);
               for (int i = l; i <= r; ++i)
               {
                 a[i] = op < 2 ? a[i] + v : v;
                 best[i] = max(best[i], a[i]);
               }
             }
             else
             {
               CHECK(tree.maximum(l, r) ==
                     *max_element(a.begin() + l, a.begin() + r + 1));
               CHECK(tree.historical_max(l, r) ==
                     *max_element(best.begin() + l, best.begin() + r + 1));
             }
           }
           for (int i = 1; i <= n; ++i)
           {
             CHECK(tree.maximum(i, i) == a[i]);
             CHECK(tree.historical_max(i, i) == best[i]);
           }
         });

  stress("historical_sum",
         [&](mt19937_64& rng)
         {
           int n = rnd(rng, 1, 60);
           record_case(n);
           vector<int> a(n + 1), sums(n + 1);
           HistoricalSum tree(n);
           for (int t = 0; t < 150; ++t)
           {
             int l = rnd(rng, 1, n), r = rnd(rng, l, n);
             if (rng() % 3 == 0) l = 1, r = n;
             int op = rnd(rng, 0, 4);
             if (op < 2)
             {
               int v = rnd(rng, -10000, 10000);
               tree.add(l, r, v);
               for (int i = l; i <= r; ++i) a[i] += v;
             }
             else if (op < 4)
             {
               int times = rnd(rng, 0, 5);
               tree.sample(l, r, times);
               for (int i = l; i <= r; ++i) sums[i] += a[i] * times;
             }
             else
             {
               auto [cur, history] = tree.query(l, r);
               CHECK(cur == accumulate(a.begin() + l, a.begin() + r + 1, 0LL));
               CHECK(history == accumulate(sums.begin() + l, sums.begin() + r + 1, 0LL));
             }
           }
           for (int i = 1; i <= n; ++i) CHECK(tree.query(i, i).second == sums[i]);
         });

  stress("suffix_cover_sums",
         [&](mt19937_64& rng)
         {
           int n = rnd(rng, 1, 15);
           record_case(n);
           vector<int> a(n + 1);
           for (int i = 1; i <= n; ++i) a[i] = rnd(rng, -3, 3);
           vector<vector<int>> g(n + 1, vector<int>(n + 1));
           for (int i = 1; i <= n; ++i)
             for (int j = i; j <= n; ++j)
             {
               set<int> missing(a.begin() + i, a.begin() + j + 1);
               for (int k = j; k >= i; --k)
               {
                 missing.erase(a[k]);
                 if (missing.empty())
                 {
                   g[i][j] = k;
                   break;
                 }
               }
             }
           vector<array<int, 4>> queries;
           vector<int> ans;
           for (int t = 0; t < 40; ++t)
           {
             int l = rnd(rng, 1, n), r = rnd(rng, l, n);
             int x = rnd(rng, 1, n), y = rnd(rng, x, n);
             queries.push_back({l, r, x, y});
             int sum = 0;
             for (int i = l; i <= r; ++i)
               for (int j = x; j <= y; ++j) sum += g[i][j];
             ans.push_back(sum);
           }
           CHECK(suffix_cover_sums(a, queries) == ans);
         });
}
