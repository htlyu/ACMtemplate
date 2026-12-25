#include "tests/test.hpp"
#include "algo/data_structure/rollback_dsu.hpp"
#include "algo/data_structure/offline_connectivity.hpp"
#include "algo/data_structure/color_path_counts.hpp"

void test()
{
  RollbackDsu empty(0);
  empty.rollback(empty.snapshot());
  CHECK(empty.pairs == 0);
  RollbackDsu d(4);
  d.unite(1, 2);
  d.unite(3, 4);
  int s = d.snapshot();
  d.unite(1, 3);
  CHECK(d.same(1, 4));
  d.rollback(s);
  CHECK(d.same(3, 4) && !d.same(1, 4));
  {
    RollbackDsu f(131072);
    for (int k = 1; k < 131072; k *= 2)
      for (int x = 1; x <= 131072; x += 2 * k)
      {
        int t = f.snapshot(), p = f.pairs;
        CHECK(f.unite(x, x + k) && f.pairs == p + k * k);
        f.rollback(t);
        CHECK(f.pairs == p);
        CHECK(f.unite(x, x + k));
      }
  }
  stress("rollback_branches",
         [&](mt19937_64& rng)
         {
           int n = rnd(rng, 1, 16);
           record_case(n);
           RollbackDsu f(n);
           vector<int> a(n + 1);
           iota(a.begin(), a.end(), 0LL);
           vector<pair<int, vector<int>>> stack;
           for (int i = 0; i < 80; ++i)
           {
             int op = rnd(rng, 0, 5);
             if (op == 0 && !stack.empty())
             {
               int j = rnd(rng, 0, stack.size() - 1);
               f.rollback(stack[j].first);
               a = stack[j].second;
               stack.resize(j);
             }
             else if (op < 2)
             {
               stack.emplace_back(f.snapshot(), a);
             }
             else
             {
               int x = rnd(rng, 1, n), y = rnd(rng, 1, n);
               int t = f.snapshot(), b = a[x], c = a[y];
               CHECK(f.unite(x, y) == (b != c));
               if (b == c) CHECK(t == f.snapshot());
               ranges::replace(a, c, b);
             }
             int pairs = 0;
             for (int x = 1; x <= n; ++x)
             {
               CHECK(f.size(x) == ranges::count(a, a[x]));
               for (int y = x; y <= n; ++y)
               {
                 CHECK(f.same(x, y) == (a[x] == a[y]));
                 pairs += a[x] == a[y];
               }
             }
             CHECK(pairs == f.pairs);
           }
         });

  OfflineConnectivity tiny(2, 3);
  tiny.add(3, 3, 1, 2);
  tiny.add(1, 1, 1, 2);
  tiny.run([](int t, const auto& f) { CHECK(f.same(1, 2) == (t != 2)); });
  stress("offline_repeat",
         [&](mt19937_64& rng)
         {
           int n = rnd(rng, 1, 12), t = rnd(rng, 0, 20);
           record_case(n, t);
           OfflineConnectivity f(n, t);
           vector<vector<int>> rows(t + 1, vector<int>(n + 1));
           for (auto& a : rows)
             for (int i = 1; i <= n; ++i) a[i] = 1LL << i;
           for (int batch : {20, 0, 10})
           {
             while (batch--)
             {
               int l = rnd(rng, 1, t + 1), r = rnd(rng, l - 1, t);
               int x = rnd(rng, 1, n), y = rnd(rng, 1, n);
               f.add(l, r, x, y);
               for (int i = l; i <= r; ++i)
               {
                 rows[i][x] |= 1LL << y;
                 rows[i][y] |= 1LL << x;
               }
             }
             int count = 0;
             as_const(f).run(
                 [&](int i, const auto& d)
                 {
                   CHECK(i == ++count);
                   auto a = rows[i];
                   for (int k = 1; k <= n; ++k)
                     for (int x = 1; x <= n; ++x)
                       if (a[x] >> k & 1) a[x] |= a[k];
                   int p = 0;
                   for (int x = 1; x <= n; ++x)
                   {
                     CHECK(d.size(x) == popcount((u64)a[x]));
                     for (int y = x; y <= n; ++y)
                     {
                       CHECK(d.same(x, y) == (a[x] >> y & 1));
                       p += a[x] >> y & 1;
                     }
                   }
                   CHECK(p == d.pairs);
                 });
             CHECK(t == count);
           }
         });

  CHECK(color_path_counts({}, {}) == vector<int>{0});
  CHECK(color_path_counts({LLONG_MAX}, {}) == vector<int>{0});
  CHECK(color_path_counts({0, 1, 2, 1}, {{1, 2}, {2, 3}}) == vector<int>({0, 5, 4, 0}));
  CHECK(color_path_counts({0, 1}, {}) == vector<int>({0, 1}));
  {
    int n = 200000;
    vector<int> c(n + 1, 1);
    vector<array<int, 2>> e;
    for (int i = 1; i < n; ++i) e.push_back({i + 1, i});
    auto ans = color_path_counts(c, e);
    CHECK(ans[1] == n * (n + 1) / 2);
    for (int i = 2; i <= n; ++i) CHECK(!ans[i]);
    iota(c.begin(), c.end(), 0LL);
    mt19937_64 gen(20261224);
    shuffle(e.begin(), e.end(), gen);
    ans = color_path_counts(c, e);
    for (int i = 1; i <= n; ++i) CHECK(ans[i] == i * (n - i + 1));
    for (auto& [u, v] : e) v = 1;
    ans = color_path_counts(c, e);
    CHECK(ans[1] == n * (n - 1) / 2 + 1);
    for (int i = 2; i <= n; ++i) CHECK(ans[i] == n);
  }
  stress("color_tree_paths",
         [&](mt19937_64& rng)
         {
           int n = rnd(rng, 1, 35), m = rnd(rng, 1, n);
           record_case(n, m);
           vector<int> c(n + 1), ans(n + 1);
           c[0] = LLONG_MIN;
           vector<array<int, 2>> e;
           vector<vector<int>> adj(n + 1);
           for (int i = 1; i <= n; ++i)
           {
             c[i] = rnd(rng, 1, m);
             if (i == n) break;
             int j = rnd(rng, i + 1, n);
             adj[i].push_back(j);
             adj[j].push_back(i);
             if (rnd(rng, 0, 1)) e.push_back({i, j});
             else e.push_back({j, i});
           }
           shuffle(e.begin(), e.end(), rng);
           auto saved = e;
           for (int i = 1; i <= n; ++i)
           {
             vector<pair<int, u64>> q{{i, 0}};
             vector<int> seen(n + 1);
             for (int j = 0; j < ssize(q); ++j)
             {
               auto [u, mask] = q[j];
               seen[u] = 1;
               mask |= 1ULL << c[u];
               if (u >= i)
                 for (u64 b = mask; b; b &= b - 1) ++ans[countr_zero(b)];
               for (int v : adj[u])
                 if (!seen[v]) q.emplace_back(v, mask);
             }
           }
           CHECK(color_path_counts(c, e) == ans);
           CHECK(e == saved);
         });
}
