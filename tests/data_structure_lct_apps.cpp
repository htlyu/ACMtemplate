#include "tests/test.hpp"
#include "algo/data_structure/recent_forest.hpp"
#include "algo/data_structure/range_components.hpp"
#include "algo/data_structure/spanning_width.hpp"
#include "algo/data_structure/jump_forest.hpp"

int connected_component_count(int n, const vector<array<int, 2>>& edges)
{
  vector<vector<int>> g(n + 1);
  for (auto [u, v] : edges)
  {
    g[u].push_back(v);
    g[v].push_back(u);
  }
  vector<int> seen(n + 1);
  int count = 0;
  for (int i = 1; i <= n; ++i)
    if (!seen[i])
    {
      ++count;
      vector<int> q{i};
      seen[i] = 1;
      for (size_t j = 0; j < q.size(); ++j)
        for (int v : g[q[j]])
          if (!seen[v])
          {
            seen[v] = 1;
            q.push_back(v);
          }
    }
  return count;
}

void test()
{
  CHECK(!minimum_spanning_width(3, {}));
  CHECK(minimum_spanning_width(1, {}) == 0);
  CHECK(minimum_spanning_width(3, {{1, 2, -1000000000}, {2, 3, 1000000000}}) ==
        2000000000);
  CHECK(minimum_spanning_width(3, {{1, 1, 0}, {1, 2, 1}, {1, 2, 3}, {2, 3, 4}}) == 1);
  RangeComponents ranges(4, {{1, 2}, {1, 2}, {2, 3}, {3, 1}, {1, 1}});
  CHECK(ranges.count(1, 5) == 2);
  CHECK(ranges.count(2, 2) == 3 && ranges.count(5, 5) == 4);
  JumpForest jumps({0, 1, 1, 1});
  CHECK(jumps.jumps(1) == 3);
  jumps.set(2, 1000000000);
  CHECK(jumps.jumps(1) == 2);
  {
    int n = 200000;
    JumpForest line(vector<int>(n + 1, 1));
    CHECK(line.jumps(1) == n);
    line.set(n / 2, 1000000000);
    CHECK(line.jumps(1) == n / 2);
    line.set(n / 2, 1);
    CHECK(line.jumps(1) == n);
    RecentForest f(n);
    for (int i = 2; i <= n; ++i) CHECK(!f.add(i - 1, i));
    CHECK(f.add(n, 1) == 1);
    CHECK(f.add(n, n) == n + 1);
    CHECK(f.add(1, n) == n);
  }
  stress("recent_forest_replacements",
         [](mt19937_64& rng)
         {
           int n = rnd(rng, 1, 12), m = rnd(rng, 0, 32);
           vector<array<int, 2>> edges(m);
           for (auto& [u, v] : edges) u = rnd(rng, 1, n), v = rnd(rng, 1, n);
           record_case(n, edges);
           RecentForest f(n);
           for (int i = 0; i < m; ++i)
           {
             auto [x, y] = edges[i];
             vector<int> part(n + 1);
             iota(part.begin(), part.end(), 0LL);
             int old = x == y ? i + 1 : 0;
             // 从新到旧加边，第一次连通 x、y 的时间就是最大瓶颈编号。
             for (int j = i - 1; !old && j >= 0; --j)
             {
               auto [u, v] = edges[j];
               int a = part[u], b = part[v];
               ranges::replace(part, a, b);
               if (part[x] == part[y]) old = j + 1;
             }
             CHECK(f.add(x, y) == old);
           }
         });

  stress("recent_forest_components",
         [&](mt19937_64& rng)
         {
           int n = rnd(rng, 1, 8), m = rnd(rng, 1, 16);
           record_case(n, m);
           vector<array<int, 2>> edges(m);
           for (auto& [u, v] : edges)
           {
             u = rnd(rng, 1, n);
             v = rnd(rng, 1, n);
           }
           record_case(edges);
           RangeComponents t(n, edges);
           for (int l = 1; l <= m; ++l)
           {
             vector<array<int, 2>> part;
             for (int r = l; r <= m; ++r)
             {
               part.push_back(edges[r - 1]);
               CHECK(t.count(l, r) == connected_component_count(n, part));
             }
           }
         });

  stress("minimum_spanning_width",
         [&](mt19937_64& rng)
         {
           int n = rnd(rng, 1, 6), m = rnd(rng, 0, 10);
           record_case(n, m);
           vector<array<int, 3>> edges(m);
           for (auto& [u, v, w] : edges)
           {
             u = rnd(rng, 1, n);
             v = rnd(rng, 1, n);
             w = rnd(rng, -4, 4);
           }
           record_case(edges);
           optional<int> ans;
           if (n == 1) ans = 0;
           for (u64 s = 1; s < (1ULL << m); ++s)
           {
             if (popcount(s) != n - 1) continue;
             vector<array<int, 2>> part;
             int lo = LLONG_MAX, hi = LLONG_MIN;
             for (int i = 0; i < m; ++i)
               if ((s >> i) & 1)
               {
                 auto [u, v, w] = edges[i];
                 part.push_back({u, v});
                 lo = min(lo, w);
                 hi = max(hi, w);
               }
             if (connected_component_count(n, part) == 1 && (!ans || hi - lo < *ans))
               ans = hi - lo;
           }
           CHECK(minimum_spanning_width(n, edges) == ans);
         });

  stress("jump_forest",
         [&](mt19937_64& rng)
         {
           int n = rnd(rng, 1, 40);
           record_case(n);
           vector<int> a(n + 1);
           for (int i = 1; i <= n; ++i) a[i] = rnd(rng, 1, 5);
           JumpForest f(a);
           for (int t = 0; t < 100; ++t)
           {
             int x = rnd(rng, 1, n);
             if (rng() & 1) f.set(x, a[x] = rnd(rng, 1, 10));
             else
             {
               int count = 0;
               for (int i = x; i <= n; i += a[i]) ++count;
               CHECK(f.jumps(x) == count);
             }
           }
         });
}
