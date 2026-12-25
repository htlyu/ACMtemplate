#include "tests/test.hpp"
#include "algo/graph/weighted_arc.hpp"
#include "algo/graph/min_plus_row.hpp"
#include "algo/graph/floyd.hpp"
#include "algo/graph/min_cycle.hpp"
#include "algo/graph/min_plus.hpp"
#include "algo/graph/floyd_power.hpp"

using Matrix = vector<vector<int>>;
using Edges = vector<array<int, 3>>;
constexpr i128 inf128 = i128(1) << 120;
static Matrix walks(int n, const Edges& e, int k)
{
  Matrix ans(n + 1, vector<int>(n + 1, inf));
  for (int s = 1; s <= n; ++s)
  {
    vector d(k + 1, vector<i128>(n + 1, inf128));
    d[0][s] = 0;
    for (int it = 1; it < n * (k + 1); ++it)
    {
      auto next = d;
      for (int j = 0; j <= k; ++j)
        for (auto [x, y, w] : e)
          if (d[j][x] != inf128)
          {
            next[j][y] = min(next[j][y], d[j][x] + w);
            if (j < k) next[j + 1][y] = min(next[j + 1][y], d[j][x] - w);
          }
      if (next == d) break;
      d = move(next);
    }
    for (int v = 1; v <= n; ++v)
      for (int j = 0; j <= k; ++j)
      {
        CHECK(d[j][v] >= LLONG_MIN);
        ans[s][v] = min<i128>(ans[s][v], d[j][v]);
      }
  }
  return ans;
}
static void check_paths(int n, const Edges& e, int k)
{
  auto d = walks(n, e, 0), q = walks(n, e, k);
  CHECK(floyd(n, e) == d);
  CHECK(discount_paths(n, e, k) == q);
}
static void check_cycle(int n, Edges e)
{
  int m = e.size();
  Matrix a(n + 1, vector<int>(n + 1, inf));
  for (int i = 0; i < m; ++i)
  {
    auto [u, v, w] = e[i];
    a[u][v] = a[v][u] = min(a[u][v], w);
    e.push_back({v, u, w});
  }
  int best = inf;
  for (int s = 1; s <= n; ++s)
  {
    auto dfs = [&](auto&& self, int u, u64 seen, i128 len) -> void
    {
      if (len >= best) return;
      if (popcount(seen) >= 3) best = min<i128>(best, len + a[u][s]);
      for (int v = s + 1; v <= n; ++v)
        if (!(seen >> v & 1) && a[u][v] != inf)
          self(self, v, seen | (1ULL << v), len + a[u][v]);
    };
    dfs(dfs, s, 1ULL << s, 0);
  }
  auto expected = pair{best, walks(n, e, 0)};
  CHECK(min_cycle(n, e) == expected);
}
static void check_matrix(const Matrix& a, const Matrix& b)
{
  Matrix want;
  if (!a.empty() && !b.empty())
  {
    want.assign(a.size(), vector<int>(b.back().size(), inf));
    for (int i = 1; i < ssize(a); ++i)
      for (int j = 1; j < ssize(b.back()); ++j)
      {
        int best = inf;
        for (int k = 1; k < ssize(b); ++k)
          if (a[i][k] != inf && b[k][j] != inf) best = min(best, a[i][k] + b[k][j]);
        want[i][j] = best;
      }
  }
  CHECK(min_plus(a, b) == want);
}
void test()
{
  int M = inf;
  vector<int> row(5, M);
  min_plus_row(row, {M, 2, M, 0, 1000000000}, -3);
  CHECK(row == vector<int>({M, -1, M, -3, 999999997}));
  min_plus_row(row, {M, 1000000000, M, -1000000000, 8}, 10);
  CHECK(row == vector<int>({M, -1, M, -999999990, 18}));
  min_plus_row(row, {M, -5, -5, -5, -5}, M);
  CHECK(row == vector<int>({M, -1, M, -999999990, 18}));
  check_cycle(0, {});
  check_cycle(2, {{1, 2, 1}, {2, 1, 0}, {2, 2, 0}});
  check_cycle(3, {{1, 2, 1}, {2, 3, 1}, {1, 3, 3}});
  check_cycle(3, {{1, 2, 1000000000}, {2, 3, 8}, {3, 1, 8}});
  check_cycle(4, {{1, 2, 999999999}, {2, 3, 3}, {3, 4, 5}, {1, 4, 999999992}, {2, 4, 3}});
  check_paths(0, {}, 4);
  check_paths(2, {{1, 2, -1000000000}}, 2);
  check_paths(3, {{1, 2, -1000000000}, {2, 3, 12}}, 1);
  check_paths(4, {{1, 2, 2}, {1, 2, 20}, {2, 3, 8}, {3, 4, 3}, {4, 1, 0}, {1, 1, 11}}, 5);
  check_paths(2, {{1, 2, 1000000000}}, 1);
  check_paths(3, {{2, 3, 10}, {1, 2, 10}}, 1);
  check_paths(1, {{1, 1, 1}}, 7);
  check_matrix({}, {});
  Matrix a = {{M}, {M, 1, 2}}, b = {{M}, {M, M, 8}, {M, 2, M}},
         c = {{M, M, M}, {M, 11, 3}};
  CHECK(min_plus(a, b, c) == Matrix({{M, M, M}, {M, 4, 3}}));
  CHECK(c[1][1] == 11);
  int W = 1000000000;
  check_matrix({{0}, {0, -W, W - 1, M, 0}}, {{0},
                                             {0, 0, W - 2, M, M},
                                             {0, M, M, W - 2, M},
                                             {0, -W, -W, -W, -W},
                                             {0, M, W - 7, -1, M}});
  CHECK(discount_paths(1, {{1, 1, 1}}, W)[1][1] == -W);
  CHECK(discount_paths(1, {{1, 1, W}}, W)[1][1] == -W * W);
  stress("cycle_incremental",
         [](mt19937_64& rng)
         {
           int n = rnd(rng, 1, 7), m = rnd(rng, 0, 24);
           Edges e;
           while (m--)
           {
             int u = rnd(rng, 1, n), v = rnd(rng, 1, n), w = rnd(rng, 0, 25);
             if (rng() % 4 == 0) w = 1000000000 - w;
             e.push_back({u, v, w});
           }
           record_case(n, e);
           check_cycle(n, e);
         });
  stress("negative_discounts",
         [](mt19937_64& rng)
         {
           int n = rnd(rng, 1, 6), m = rnd(rng, 0, 15), k = rnd(rng, 0, 5);
           vector<int> p(n + 1);
           if (rng() % 2)
             for (int& v : p) v = rnd(rng, -100, 100);
           Edges e;
           while (m--)
           {
             int u = rnd(rng, 1, n), v = rnd(rng, 1, n);
             e.push_back({u, v, rnd(rng, 0, 50) + p[v] - p[u]});
           }
           record_case(n, k, e);
           check_paths(n, e, k);
         });
  stress("rectangular_min_plus",
         [](mt19937_64& rng)
         {
           int n = rnd(rng, 0, 8), m = rnd(rng, 0, 8), k = rnd(rng, 0, 8);
           Matrix a(n + 1, vector<int>(m + 1)), b(m + 1, vector<int>(k + 1));
           auto gen = [&](Matrix& a)
           {
             for (auto& row : a)
               for (int& v : row)
               {
                 switch (rng() % 5)
                 {
                   case 0:
                     v = inf;
                     break;
                   case 1:
                     v = 1000000000 - rnd(rng, 1, 16);
                     break;
                   case 2:
                     v = -1000000000 + rnd(rng, 0, 16);
                     break;
                   default:
                     v = rnd(rng, -500, 500);
                 }
               }
           };
           gen(a);
           gen(b);
           record_case(a, b);
           check_matrix(a, b);
         });
}
