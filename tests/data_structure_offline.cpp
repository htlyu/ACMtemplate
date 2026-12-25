#include "tests/test.hpp"
#include "algo/data_structure/rollback_dsu.hpp"
#include "algo/data_structure/offline_connectivity.hpp"
#include "algo/data_structure/rectangle_union.hpp"
#include "algo/data_structure/color_path_counts.hpp"
#include "algo/data_structure/unique_subarrays.hpp"

void test()
{
  CHECK(rectangle_union_area({}) == 0);
  CHECK(unique_subarrays({0, 0, 3}) == 3);
  CHECK(unique_subarrays({}) == 0);
  CHECK(rectangle_union_area({{-1000000000, 0, 1000000000, 1}}) == 2000000000);
  CHECK(rectangle_union_area({{0, 0, 3, 3}, {3, 3, 0, 0}, {1, 1, 2, 2}}) == 9);
  CHECK(unique_subarrays({0}) == 0);
  CHECK(color_path_counts({0, 1}, {}) == vector<int>({0, 1}));
  bool called = false;
  OfflineConnectivity(1, 0).run([&](int, const RollbackDsu&) { called = true; });
  CHECK(!called);

  stress("rectangle_union",
         [&](mt19937_64& rng)
         {
           int n = rnd(rng, 0, 20);
           record_case(n);
           vector<array<int, 4>> rects;
           set<pair<int, int>> covered;
           for (int i = 0; i < n; ++i)
           {
             int x = rnd(rng, -6, 6), y = rnd(rng, -6, 6);
             int u = rnd(rng, -6, 6), v = rnd(rng, -6, 6);
             rects.push_back({x, y, u, v});
             for (int a = min(x, u); a < max(x, u); ++a)
               for (int b = min(y, v); b < max(y, v); ++b) covered.emplace(a, b);
           }
           CHECK(rectangle_union_area(rects) == ssize(covered));
         });

  stress("unique_subarrays",
         [&](mt19937_64& rng)
         {
           int n = rnd(rng, 1, 30), ans = 0;
           record_case(n);
           vector<int> a(n + 1);
           for (int i = 1; i <= n; ++i) a[i] = rnd(rng, -3, 3);
           for (int l = 1; l <= n; ++l)
           {
             map<int, int> count;
             for (int r = l; r <= n; ++r)
             {
               ++count[a[r]];
               ans += ranges::any_of(count, [](auto kv) { return kv.second == 1; });
             }
           }
           CHECK(unique_subarrays(a) == ans);
         });

  stress("offline_connectivity",
         [&](mt19937_64& rng)
         {
           int n = rnd(rng, 1, 10), q = rnd(rng, 1, 15);
           record_case(n, q);
           OfflineConnectivity time(n, q);
           vector<vector<pair<int, int>>> active(q + 1);
           for (int i = 0; i < 25; ++i)
           {
             int x = rnd(rng, 1, n), y = rnd(rng, 1, n);
             int l = rnd(rng, 1, q), r = rnd(rng, l, q);
             time.add(l, r, x, y);
             for (int t = l; t <= r; ++t) active[t].emplace_back(x, y);
           }
           int t = 0;
           time.run(
               [&](int i, const RollbackDsu& d)
               {
                 CHECK(i == ++t);
                 vector<vector<int>> g(n + 1);
                 for (auto [x, y] : active[i])
                 {
                   g[x].push_back(y);
                   g[y].push_back(x);
                 }
                 int pairs = 0;
                 for (int x = 1; x <= n; ++x)
                 {
                   vector<int> seen(n + 1), que{x};
                   seen[x] = 1;
                   for (size_t j = 0; j < que.size(); ++j)
                     for (int y : g[que[j]])
                       if (!seen[y])
                       {
                         seen[y] = 1;
                         que.push_back(y);
                       }
                   CHECK(d.size(x) == static_cast<int>(que.size()));
                   for (int y = x; y <= n; ++y)
                   {
                     CHECK(d.same(x, y) == seen[y]);
                     pairs += seen[y];
                   }
                 }
                 CHECK(d.pairs == pairs);
               });
           CHECK(t == q);
         });

  stress("color_path_counts",
         [&](mt19937_64& rng)
         {
           int n = rnd(rng, 1, 20);
           record_case(n);
           vector<int> color(n + 1), ans(n + 1);
           vector<array<int, 2>> edges;
           vector<vector<int>> g(n + 1);
           for (int i = 1; i <= n; ++i)
           {
             color[i] = rnd(rng, 1, n);
             if (i == 1) continue;
             int p = rnd(rng, 1, i - 1);
             edges.push_back({p, i});
             g[p].push_back(i);
             g[i].push_back(p);
           }
           for (int x = 1; x <= n; ++x)
           {
             auto dfs = [&](auto&& self, int u, int p, u64 mask) -> void
             {
               mask |= 1ULL << color[u];
               if (u >= x)
                 for (int c = 1; c <= n; ++c) ans[c] += (mask >> c) & 1;
               for (int v : g[u])
                 if (v != p) self(self, v, u, mask);
             };
             dfs(dfs, x, 0, 0);
           }
           CHECK(color_path_counts(color, edges) == ans);
         });
}
