#include "tests/test.hpp"
#include "algo/data_structure/dsu.hpp"
#include "algo/data_structure/relation_dsu.hpp"
#include "algo/data_structure/queue_dsu.hpp"
#include "algo/data_structure/xor_dsu.hpp"

void test()
{
  Dsu no_nodes(0);
  QueueDsu queues(0);
  RelationDsu trivial(2, 1);
  CHECK(trivial.relation(1, 2) == -1);
  CHECK(trivial.unite(1, 2, 0) && trivial.relation(2, 1) == 0);
  {
    int n = 1LL << 18;
    Dsu d(n);
    for (int w = 1; w < n; w *= 2)
      for (int x = 1; x <= n; x += 2 * w)
      {
        CHECK(d.unite(x, x + w));
        CHECK(d.size(x) == 2 * w);
      }
    for (int x = n; x >= 1; --x)
    {
      CHECK(d.find(x) == d.find(1) && d.size(x) == n);
      CHECK(!d.unite(x, n));
    }
  }
  // 不同队列选任意成员即可拼接。穷举六个单点队列的所有有序合并。
  auto explore = [&](auto&& self, QueueDsu d, vector<vector<int>> lines) -> void
  {
    for (int i = 0; i < ssize(lines); ++i)
    {
      auto& a = lines[i];
      CHECK(!d.append(a.front(), a.back()));
      for (int x = 0; x < ssize(a); ++x)
        for (int y = 0; y < ssize(a); ++y)
          CHECK(d.between(a[x], a[y]) == max(0LL, abs(x - y) - 1));
      for (int j = 0; j < ssize(lines); ++j)
        if (i != j)
        {
          CHECK(d.between(a.back(), lines[j].back()) == -1);
          auto t = d;
          auto b = lines;
          CHECK(t.append(a.back(), b[j].back()));
          b[j].insert(b[j].end(), a.begin(), a.end());
          b.erase(b.begin() + i);
          self(self, t, move(b));
        }
    }
  };
  explore(explore, QueueDsu(6), {{1}, {2}, {3}, {4}, {5}, {6}});

  stress("dsu_connectivity",
         [](mt19937_64& rng)
         {
           int n = rnd(rng, 1, 24);
           record_case(n);
           Dsu d(n);
           vector<vector<int>> g(n + 1);
           for (int i = 0; i < 60; ++i)
           {
             int x = rnd(rng, 1, n), y = rnd(rng, 1, n);
             vector<int> q{x}, seen(n + 1);
             seen[x] = 1;
             for (int j = 0; j < ssize(q); ++j)
               for (int v : g[q[j]])
                 if (!seen[v]) q.push_back(v), seen[v] = 1;
             CHECK(d.same(x, y) == bool(seen[y]) && d.size(x) == ssize(q));
             if (rng() & 1)
             {
               CHECK(d.unite(x, y) == !seen[y]);
               g[x].push_back(y);
               g[y].push_back(x);
             }
           }
         });
  stress("relation_assignments",
         [](mt19937_64& rng)
         {
           int n = rnd(rng, 1, 5), k = rnd(rng, 2, 4), count = 1;
           record_case(n, k);
           RelationDsu d(n, k);
           for (int i = 1; i < n; ++i) count *= k;
           vector<array<int, 6>> a(count);
           for (int i = 0; i < count; ++i)
           {
             int z = i;
             for (int j = 2; j <= n; ++j) a[i][j] = z % k, z /= k;
           }
           for (int i = 0; i < 30; ++i)
           {
             int x = rnd(rng, 1, n), y = rnd(rng, 1, n), w = rnd(rng, 0, k - 1);
             auto diff = [&](const auto& b) { return (b[x] - b[y] + k) % k; };
             int known = diff(a[0]);
             bool ok = false;
             for (auto& b : a)
             {
               ok |= diff(b) == w;
               if (diff(b) != known) known = -1;
             }
             CHECK(d.relation(x, y) == known);
             CHECK(d.unite(x, y, w) == ok);
             if (ok) erase_if(a, [&](const auto& b) { return diff(b) != w; });
           }
         });
  stress("relation_large_modulus",
         [](mt19937_64& rng)
         {
           int n = rnd(rng, 2, 18), k = 2000000000 - rnd(rng, 0, 20);
           record_case(n, k);
           RelationDsu d(n, k);
           vector<int> a(n + 1), order(n);
           for (int& x : a) x = rng() % k;
           iota(order.begin(), order.end(), 1LL);
           shuffle(order.begin(), order.end(), rng);
           auto diff = [&](int x, int y) { return (a[x] - a[y] + k) % k; };
           for (int w = 1; w < n; w *= 2)
             for (int i = 0; i + w < n; i += 2 * w)
             {
               int x = order[i + w - 1], y = order[min(n, i + 2 * w) - 1];
               if (rng() & 1) swap(x, y);
               CHECK(d.relation(x, y) == -1);
               CHECK(d.unite(x, y, diff(x, y)));
             }
           for (int x = 1; x <= n; ++x)
             for (int y = 1; y <= n; ++y)
             {
               int v = diff(x, y);
               CHECK(d.relation(x, y) == v);
               CHECK(!d.unite(x, y, (v + 1) % k));
               CHECK(d.unite(x, y, v));
             }
         });
  stress("xor_labels_copy",
         [](mt19937_64& rng)
         {
           int n = rnd(rng, 4, 18);
           record_case(n);
           XorDsu d;
           vector<int> key{LLONG_MIN, LLONG_MAX, 0, -1}, owner(n), a(n);
           while (ssize(key) < n)
           {
             int x = (int)rng();
             if (find(key.begin(), key.end(), x) == key.end()) key.push_back(x);
           }
           iota(owner.begin(), owner.end(), 0LL);
           for (int i = 0; i < 60; ++i)
           {
             int x = rnd(rng, 0, n - 1), y = rnd(rng, 0, n - 1);
             int w = (rng() & 1) ? (int)rng() : a[x] ^ a[y];
             int rx = owner[x], ry = owner[y], delta = w ^ a[x] ^ a[y];
             auto before = d;
             if (rx != ry)
             {
               CHECK(!d.difference(key[x], key[y]));
               for (int j = 0; j < n; ++j)
                 if (owner[j] == rx) owner[j] = ry, a[j] ^= delta;
             }
             else CHECK(d.difference(key[x], key[y]) == (a[x] ^ a[y]));
             CHECK(d.unite(key[x], key[y], w) == (rx != ry || !delta));
             CHECK(d.difference(key[y], key[x]) == (a[x] ^ a[y]));
             if (rx != ry) CHECK(!before.difference(key[x], key[y]));
           }
         });
}
