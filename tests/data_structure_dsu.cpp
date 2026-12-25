#include "tests/test.hpp"
#include "algo/data_structure/relation_dsu.hpp"
#include "algo/data_structure/queue_dsu.hpp"
#include "algo/data_structure/xor_dsu.hpp"

void test()
{
  int n = 200000;
  QueueDsu long_chain(n);
  for (int i = 1; i < n; ++i) CHECK(long_chain.append(i, i + 1));
  CHECK(long_chain.between(1, n) == n - 2);
  CHECK(long_chain.between(n / 2, n / 2) == 0);
  CHECK(!long_chain.append(1, n));
  XorDsu wide;
  CHECK(!wide.difference(LLONG_MIN, LLONG_MAX));
  CHECK(wide.unite(LLONG_MIN, LLONG_MAX, LLONG_MIN));
  CHECK(wide.difference(LLONG_MIN, LLONG_MAX) == LLONG_MIN);

  stress("relation_dsu",
         [&](mt19937_64& rng)
         {
           int n = rnd(rng, 1, 12), k = rnd(rng, 2, 5);
           record_case(n, k);
           RelationDsu d(n, k);
           vector<vector<pair<int, int>>> g(n + 1);
           for (int t = 0; t < 50; ++t)
           {
             int x = rnd(rng, 1, n), y = rnd(rng, 1, n), a = rnd(rng, 0, k - 1);
             vector<int> diff(n + 1, -1), que{x};
             diff[x] = 0;
             for (size_t i = 0; i < que.size(); ++i)
             {
               int u = que[i];
               for (auto [v, w] : g[u])
                 if (diff[v] == -1)
                 {
                   diff[v] = (diff[u] + w) % k;
                   que.push_back(v);
                 }
             }
             CHECK(d.relation(x, y) == diff[y]);
             CHECK(d.unite(x, y, a) == (diff[y] == -1 || diff[y] == a));
             if (diff[y] == -1)
             {
               g[x].emplace_back(y, a);
               g[y].emplace_back(x, (k - a) % k);
             }
           }
         });

  stress("queue_dsu",
         [&](mt19937_64& rng)
         {
           int n = rnd(rng, 1, 24);
           record_case(n);
           QueueDsu d(n);
           vector<vector<int>> queues(n + 1);
           vector<int> owner(n + 1);
           for (int i = 1; i <= n; ++i)
           {
             queues[i] = {i};
             owner[i] = i;
           }
           for (int t = 0; t < 80; ++t)
           {
             int x = rnd(rng, 1, n), y = rnd(rng, 1, n);
             auto& a = queues[owner[x]];
             auto& b = queues[owner[y]];
             if (rng() & 1)
             {
               CHECK(d.append(x, y) == (&a != &b));
               if (&a != &b)
               {
                 for (int u : a)
                 {
                   owner[u] = owner[y];
                   b.push_back(u);
                 }
                 a.clear();
               }
             }
             else if (&a != &b)
             {
               CHECK(d.between(x, y) == -1);
             }
             else
             {
               int gap = abs(find(a.begin(), a.end(), x) - find(a.begin(), a.end(), y));
               CHECK(d.between(x, y) == max(0LL, gap - 1));
             }
           }
         });

  stress("xor_dsu",
         [&](mt19937_64& rng)
         {
           int n = rnd(rng, 1, 12);
           record_case(n);
           XorDsu d;
           vector<vector<pair<int, int>>> g(n + 1);
           auto key = [](int i) { return (i - 3) * 1000000000LL; };
           for (int t = 0; t < 60; ++t)
           {
             int x = rnd(rng, 1, n), y = rnd(rng, 1, n), a = rnd(rng, 0, 15);
             vector<optional<int>> diff(n + 1);
             vector<int> que{x};
             diff[x] = 0;
             for (size_t i = 0; i < que.size(); ++i)
             {
               int u = que[i];
               for (auto [v, w] : g[u])
                 if (!diff[v])
                 {
                   diff[v] = *diff[u] ^ w;
                   que.push_back(v);
                 }
             }
             CHECK(d.difference(key(x), key(y)) == diff[y]);
             CHECK(d.unite(key(x), key(y), a) == (!diff[y] || *diff[y] == a));
             if (!diff[y])
             {
               g[x].emplace_back(y, a);
               g[y].emplace_back(x, a);
             }
           }
         });
}
