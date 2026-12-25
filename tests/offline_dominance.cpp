#include "tests/test.hpp"
#include "algo/data_structure/radix_sort.hpp"
#include "algo/data_structure/scan_axes.hpp"
#include "algo/data_structure/rectangle_sum.hpp"
#include "algo/data_structure/box_sum.hpp"
#include "algo/data_structure/dominance_chain.hpp"
#include "algo/data_structure/strict_dominance.hpp"
#include "algo/data_structure/parallel_kth.hpp"

void test()
{
  vector<pair<int, int>> scratch, keys{{LLONG_MAX, 2}, {LLONG_MIN, 1}, {LLONG_MAX, 0}};
  radix_sort(keys, scratch);
  CHECK((keys == vector<pair<int, int>>{{LLONG_MIN, 1}, {LLONG_MAX, 2}, {LLONG_MAX, 0}}));
  keys.clear();
  radix_sort(keys, scratch);
  CHECK(keys.empty());
  vector<array<int, 2>> two{{LLONG_MIN, 1}, {LLONG_MIN, 1}};
  vector<array<int, 4>> same{{LLONG_MIN, 1, LLONG_MIN, 1}};
  vector<int> indices;
  scan_axes(two, same, {1, 0},
            [&](int, int i, bool point)
            {
              CHECK(point == (i == 0 || i == 1));
              indices.push_back(i);
            });
  CHECK(indices == vector<int>({-1, 0, 1, 2, -1, 0, 1, 2}));
  stress("radix_sort",
         [](mt19937_64& rng)
         {
           int n = rng() % 170;
           vector<pair<int, int>> a, b;
           for (int i = 0; i < n; i++)
             a.emplace_back(i % 2 ? (int)rng() : rnd(rng, -5, 5), i);
           auto e = a;
           ranges::stable_sort(e, {}, &pair<int, int>::first);
           radix_sort(a, b);
           CHECK(a == e);
         });
  vector<array<int, 5>> conflict;
  for (int i = 0; i < 180; ++i)
  {
    if (i < 90) conflict.push_back({i, i == 89 ? 91 : 90 - i, i ? i % 30 + 1 : 0, 0, 1});
    else conflict.push_back({i, 100, 0, 0, 1});
  }
  CHECK(dominance_chain(conflict) == 91);
  for (int n : {63, 64, 65, 127, 128, 129})
  {
    vector a(n + 1, vector<int>(4));
    for (int i = 1; i <= n; i++) a[i] = {0, n - i, (n - i) / 2, n - i};
    auto s = strict_dominance(a), t = strict_dominance(a, true);
    for (int i = 1; i <= n; i++)
    {
      CHECK(ssize(t[i].w) == n / 64 + 1);
      for (int j = 1; j <= n; j++)
      {
        bool ok = (n - i) / 2 > (n - j) / 2;
        CHECK(s[i][j] == ok);
        CHECK(((t[i].w[j / 64] >> (j % 64)) & 1) == ok);
      }
    }
  }
  CHECK(rectangle_sum({{1, 1, -1000000000}}, {{2, 1, 3, 1}})[0] == 0);
  CHECK(box_sum({{1, 1, 1, -1000000000}}, {{1, 1, 1, 1, 1, 1}})[0] == -1000000000);
  CHECK(rectangle_sum({{1, 1, 1000000000}, {1, 1, 1000000000}}, {{1, 1, 1, 1}})[0] ==
        2000000000);
  CHECK(rectangle_sum({{-1000000000, 1000000000, 8}},
                      {{-1000000000, 0, 0, 1000000000}})[0] == 8);
  CHECK(box_sum({{-1000000000, -1000000000, -1000000000, 5}},
                {{-1000000000, -1000000000, -1000000000, 0, 1000000000, 0}})[0] == 5);
  CHECK(!dominance_chain({}));
  CHECK(dominance_chain({{1, 2, 3, 4, 1000000000}, {1, 2, 3, 4, 1000000000}}) ==
        2000000000);
  CHECK(dominance_chain({{1, 2, 3, 4, -1000000000}}) == -1000000000);
  vector<array<int, 5>> odd(65537);
  for (int i = 0; i < ssize(odd); i++) odd[i] = {i, i, -i / 51, 0, 1000000000};
  CHECK(dominance_chain(odd) == 51000000000);
  CHECK(dominance_chain({{0, 0, 0, 0, -4}, {0, 0, 0, 0, -1}}) == -1);
  CHECK(parallel_kth({0}, {}).empty());
  // 含负数，末尾还有多余的修改，原询问编号在分流后仍然有效。
  CHECK(parallel_kth({0, -1, 0}, {{'Q', 2, 2, 1},
                                  {'C', 2, -2, 0},
                                  {'Q', 1, 2, 1},
                                  {'Q', 1, 1, 1},
                                  {'C', 1, 0, 0}}) == vector<int>({0, -2, -1}));
  CHECK(parallel_kth({0, LLONG_MIN}, {{'C', 1, LLONG_MAX, 0}}).empty());
  CHECK(parallel_kth({0, 1, 2, 0}, {{'Q', 2, 3, 2}}) == vector<int>({2}));
  {
    vector<int> a(4098);
    for (int i = 0; i < 63; i++) a[1 + i] = 1LL << i;
    vector<array<int, 4>> q{{'Q', 1, 4097, 4034},   {'Q', 1, 4097, 4035},
                            {'C', 1, LLONG_MIN, 0}, {'C', 4097, LLONG_MAX, 0},
                            {'Q', 1, 4097, 1},      {'Q', 1, 4097, 4097}};
    CHECK(parallel_kth(a, q) == vector<int>({0, 1, LLONG_MIN, LLONG_MAX}));
  }
  CHECK(parallel_kth({0, LLONG_MAX, LLONG_MIN},
                     {{'Q', 1, 2, 1}, {'C', 2, LLONG_MAX}, {'Q', 1, 2, 1}}) ==
        vector<int>({LLONG_MIN, LLONG_MAX}));
  // 除了 Q，别的字母都是修改。漏收新值会把 100 答成 9。
  CHECK(
      parallel_kth({0, 5, 9},
                   {{'R', 1, 100, 0}, {'Q', 1, 2, 2}, {'M', 2, 7, 0}, {'Q', 1, 2, 1}}) ==
      vector<int>({100, 7}));
  stress("orthogonal_sums",
         [](mt19937_64& rng)
         {
           int n = rnd(rng, 0, 30), m = rnd(rng, 1, 35);
           auto coord = [&] { return rnd(rng, -5, 5); };
           vector<array<int, 3>> points;
           vector<array<int, 4>> points3, rect;
           vector<array<int, 6>> boxes;
           vector<int> ans, ans3;
           for (int i = 0; i < n; ++i)
           {
             int x = coord(), y = coord(), z = coord(), w = rnd(rng, -100, 100);
             points.push_back({x, y, w});
             points3.push_back({x, y, z, w});
           }
           while (m--)
           {
             int x = coord(), y = coord(), z = coord();
             int r = rnd(rng, x, 5), t = rnd(rng, y, 5), h = rnd(rng, z, 5);
             rect.push_back({x, y, r, t});
             boxes.push_back({x, y, z, r, t, h});
             int a = 0, b = 0;
             for (auto [i, j, k, w] : points3)
               if (x <= i && i <= r && y <= j && j <= t)
               {
                 a += w;
                 if (z <= k && k <= h) b += w;
               }
             ans.push_back(a);
             ans3.push_back(b);
           }
           CHECK(rectangle_sum(points, rect) == ans);
           CHECK(box_sum(points3, boxes) == ans3);
         });
  stress("dominance_chain",
         [](mt19937_64& rng)
         {
           int n = rnd(rng, 1, 42);
           vector<array<int, 5>> p(n);
           for (auto& row : p)
             for (int& x : row) x = rnd(rng, -2, 2);
           auto got = dominance_chain(p);
           ranges::sort(p);
           vector<int> dp(n);
           for (int i = 0; i < n; ++i)
           {
             dp[i] = p[i][4];
             for (int j = 0; j < i; ++j)
             {
               bool ok = true;
               for (int d = 0; d < 4; ++d) ok &= p[j][d] <= p[i][d];
               if (ok) dp[i] = max(dp[i], dp[j] + p[i][4]);
             }
           }
           CHECK(got == ranges::max(dp));
         });
  stress("strict_dominance",
         [](mt19937_64& rng)
         {
           int n = rnd(rng, 1, 85), d = rnd(rng, 1, 8);
           vector a(n + 1, vector<int>(d + 1));
           for (auto& row : a)
             for (int& x : row) x = rnd(rng, -4, 4);
           auto ans = strict_dominance(a), full = strict_dominance(a, true);
           for (int i = 1; i <= n; ++i)
           {
             CHECK(!ans[i][0]);
             for (int j = 1; j <= n; ++j)
             {
               bool ok = true;
               for (int k = 1; k <= d; ++k) ok &= a[j][k] < a[i][k];
               CHECK(ok == ans[i][j]);
               CHECK(full[i][j] == ok);
               CHECK(bool(full[i].w[j / 64] >> (j % 64) & 1) == ok);
             }
           }
         });
  stress("parallel_kth",
         [](mt19937_64& rng)
         {
           int n = rnd(rng, 1, 50), m = rnd(rng, 1, 100);
           vector<int> a(n + 1);
           for (int& x : a) x = rnd(rng, -10, 10);
           vector<int> initial = a, expected;
           vector<array<int, 4>> ops;
           while (m--)
           {
             int l = rnd(rng, 1, n);
             if (rng() & 1)
             {
               int r = rnd(rng, l, n), k = rnd(rng, 1, r - l + 1);
               vector<int> v(a.begin() + l, a.begin() + r + 1);
               ranges::sort(v);
               ops.push_back({'Q', l, r, k});
               expected.push_back(v[k - 1]);
             }
             else
             {
               a[l] = rnd(rng, -20, 20);
               ops.push_back({'C', l, a[l]});
             }
           }
           CHECK(parallel_kth(initial, ops) == expected);
         });
}
