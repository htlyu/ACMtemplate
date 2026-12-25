#include "tests/test.hpp"
#include "algo/data_structure/fenwick.hpp"
#include "algo/data_structure/fenwick_2d.hpp"
#include "algo/data_structure/range_fenwick.hpp"
#include "algo/data_structure/range_fenwick_2d.hpp"
#include "algo/data_structure/offline_rectangle_sum.hpp"
#include "algo/data_structure/subarray_minimum_sums.hpp"

void test()
{
  for (int x : {0LL, 1LL, 1000000LL})
  {
    CHECK(Fenwick2D(x, 0).sum(x, 0) == 0);
    CHECK(Fenwick2D(0, x).sum(0, x) == 0);
    CHECK(RangeFenwick2D(x, 0).sum(x, 0) == 0);
    CHECK(RangeFenwick2D(0, x).sum(0, x) == 0);
  }
  {
    int a = -1000000000, b = 1000000000, w = b - a + 1;
    vector<array<int, 4>> q{{a, a, b, b}, {a, a, a, a}, {b, b, b, b}};
    auto v = offline_rectangle_sum(
        {{a, a, b, b, a}, {a, a, b, b, 1}, {a, a, b, b, b}, {b, b, b, b, a}}, q);
    CHECK(v == vector<int>({w * w + a, 1, 1 + a}));
    CHECK(offline_rectangle_sum({{a, 0, b, 0, b}, {a, 1, b - 1, 1, 1}}, q)[0] ==
          w * b + w - 1);
    CHECK(offline_rectangle_sum({{a, 0, b, 0, a}}, q)[0] == w * a);
    const int big = 1000000000;
    vector<int> high(100003, big);
    high[0] = 0;
    auto s = subarray_minimum_sums(high, {{1, 100002}, {100001, 100002}, {50000, 50000}});
    CHECK(s == vector<int>({big * (100002LL * 100003 / 2), big * 3, big}));
    iota(high.begin(), high.end(), 0LL);
    ranges::reverse(high.begin() + 1, high.end());
    int n = ssize(high) - 1;
    CHECK(subarray_minimum_sums(high, {{1, n}})[0] == n * (n + 1) * (n + 2) / 6);
  }
  {
    // 长度取偶数和奇数各一次，正负数混加。
    const int big = 1000000000;
    for (int n : {6, 7})
    {
      Fenwick f(n);
      Fenwick2D g(n, 1);
      for (auto [i, x] : vector<pair<int, int>>{{1, -1}, {5, big}, {n, 1}})
      {
        f.add(i, x);
        g.add(i, 1, x);
      }
      CHECK(f.sum(n) == big && f.sum(5, 5) == big && f.sum(n, n) == 1);
      CHECK(g.sum(n, 1) == big && g.sum(5, 1, 5, 1) == big);
    }
    // 奇数终点多取的差分点贡献为零，两个方向可同时发生。
    RangeFenwick f(5);
    RangeFenwick2D g(5, 5);
    f.add(2, 5, -big);
    g.add(2, 2, 5, 5, -big);
    CHECK(f.sum(1) == 0 && f.sum(5, 5) == -big);
    CHECK(g.sum(1, 1) == 0 && g.sum(1, 4) == 0 && g.sum(4, 1) == 0);
    CHECK(g.sum(5, 5, 5, 5) == -big);
    stress("fenwick_extreme",
           [](mt19937_64& rng)
           {
             int n = rnd(rng, 1, 10), m = rnd(rng, 1, 10);
             record_case(n, m);
             RangeFenwick2D t(n, m);
             vector<vector<int>> a(n + 1, vector<int>(m + 1));
             for (int it = 0; it < 75; ++it)
             {
               int x = rnd(rng, 1, n), y = rnd(rng, 1, m);
               int r = rnd(rng, x, n), s = rnd(rng, y, m);
               if (rng() & 1)
               {
                 int v = (rng() & 1) ? 1000000000 : -1000000000;
                 t.add(x, y, r, s, v);
                 for (int i = x; i <= r; ++i)
                   for (int j = y; j <= s; ++j) a[i][j] += v;
               }
               else
               {
                 int expected = 0;
                 for (int i = x; i <= r; ++i)
                   for (int j = y; j <= s; ++j) expected += a[i][j];
                 CHECK(t.sum(x, y, r, s) == expected);
               }
             }
           });
  }

  RangeFenwick2D cell(1, 1);
  cell.add(1, 1, 1, 1, -1000000000);
  CHECK(cell.sum(1, 1, 1, 1) == -1000000000);
  RangeFenwick line(6);
  RangeFenwick2D grid(6, 6);
  for (int i : {2, 3, 4})
  {
    int v = i == 4 ? -1000000000LL : 1000000000LL;
    line.add(i, i, v);
    grid.add(i, i, i, i, v);
    CHECK(line.sum(i, i) == v);
    CHECK(grid.sum(i, i, i, i) == v);
  }
  CHECK(line.sum(3, 4) == 0 && line.sum(4) == 1000000000);
  CHECK(grid.sum(3, 3, 4, 4) == 0 && grid.sum(4, 4) == 1000000000);
  grid.add(2, 2, 4, 4, -1000000000);
  CHECK(grid.sum(2, 2, 2, 2) == 0 && grid.sum(2, 3, 2, 3) == -1000000000);

  CHECK(offline_rectangle_sum({}, {}).empty());
  CHECK(offline_rectangle_sum({}, {{1, 1, 1, 1}}) == vector<int>{0});
  CHECK(offline_rectangle_sum({{1, 1, 1000000000, 1000000000, 9}},
                              {{1, 1, 1000000000, 1000000000}})[0] ==
        9000000000000000000);
  CHECK(offline_rectangle_sum({{1, 1, 1, 1, -1000000000}}, {{1, 1, 1, 1}})[0] ==
        -1000000000);

  stress("range_fenwick",
         [&](mt19937_64& rng)
         {
           int n = rnd(rng, 1, 50);
           record_case(n);
           RangeFenwick f(n);
           vector<int> a(n + 1);
           for (int t = 0; t < 100; ++t)
           {
             int l = rnd(rng, 1, n), r = rnd(rng, l, n);
             if (rng() & 1)
             {
               int d = rnd(rng, -10000, 10000);
               f.add(l, r, d);
               for (int i = l; i <= r; ++i) a[i] += d;
             }
             else
             {
               CHECK(f.sum(l, r) == accumulate(a.begin() + l, a.begin() + r + 1, 0LL));
               CHECK(f.sum(r) == accumulate(a.begin() + 1, a.begin() + r + 1, 0LL));
             }
           }
         });

  stress("fenwick_grid",
         [&](mt19937_64& rng)
         {
           int n = rnd(rng, 1, 15), m = rnd(rng, 1, 15);
           record_case(n, m);
           vector<vector<int>> a(n + 1, vector<int>(m + 1));
           Fenwick2D p(n, m);
           RangeFenwick2D f(n, m);
           for (int t = 0; t < 80; ++t)
           {
             int l = rnd(rng, 1, n), r = rnd(rng, l, n);
             int u = rnd(rng, 1, m), v = rnd(rng, u, m);
             if (rng() & 1)
             {
               int d = rnd(rng, -10000, 10000);
               f.add(l, u, r, v, d);
               for (int i = l; i <= r; ++i)
                 for (int j = u; j <= v; ++j)
                 {
                   a[i][j] += d;
                   p.add(i, j, d);
                 }
             }
             else
             {
               int ans = 0;
               for (int i = l; i <= r; ++i)
                 for (int j = u; j <= v; ++j) ans += a[i][j];
               CHECK(f.sum(l, u, r, v) == ans && p.sum(l, u, r, v) == ans);
             }
           }
         });

  stress("subarray_minimum_sums",
         [&](mt19937_64& rng)
         {
           int n = rnd(rng, 1, 15);
           record_case(n);
           vector<int> a(n + 1);
           for (int i = 1; i <= n; ++i) a[i] = rnd(rng, -3, 3);
           if (rng() & 1) a[1] = -1000000000;
           vector<pair<int, int>> queries;
           vector<int> ref;
           for (int l = 1; l <= n; ++l)
           {
             int sum = 0;
             for (int r = l; r <= n; ++r)
             {
               int mn = LLONG_MAX;
               for (int i = r; i >= l; --i)
               {
                 mn = min(mn, a[i]);
                 sum += mn;
               }
               queries.emplace_back(l, r);
               ref.push_back(sum);
             }
           }
           CHECK(subarray_minimum_sums(a, queries) == ref);
         });

  stress("offline_rectangle_sum",
         [&](mt19937_64& rng)
         {
           int n = rnd(rng, 0, 20), m = rnd(rng, 1, 20);
           record_case(n, m);
           vector<array<int, 5>> updates;
           vector<array<int, 4>> queries;
           // 一半是大矩形配小权，一半是 1e9 附近的小矩形配大权，答案都不超界。
           bool small = rng() & 1;
           int weight = small ? 1000000000 : 40;
           auto interval = [&]()
           {
             int l = rnd(rng, 1, 50000), r = rnd(rng, l, 50000);
             if (small) return pair{1000000000 - l % 50 - r % 50, 1000000000 - l % 50};
             return pair{l * 2000, r * 2000};
           };
           for (int i = 0; i < n; ++i)
           {
             auto [x, u] = interval();
             auto [y, v] = interval();
             updates.push_back({x, y, u, v, rnd(rng, -weight, weight)});
           }
           vector<int> ans;
           for (int i = 0; i < m; ++i)
           {
             auto [x, u] = interval();
             auto [y, v] = interval();
             queries.push_back({x, y, u, v});
             int sum = 0;
             for (auto [a, b, c, d, w] : updates)
             {
               int dx = max(0LL, min(u, c) - max(x, a) + 1);
               int dy = max(0LL, min(v, d) - max(y, b) + 1);
               sum += dx * dy * w;
             }
             ans.push_back(sum);
           }
           CHECK(offline_rectangle_sum(updates, queries) == ans);
         });
}
