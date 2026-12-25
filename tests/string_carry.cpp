#include "tests/test.hpp"
#include "algo/string/carry_trie.hpp"
#include "algo/string/neighborhood_xor.hpp"
#include "algo/string/subtree_distance_xor.hpp"
void test()
{
  CarryTrie<64> t;
  int r = 0, w = 0;
  t.insert(r, 0);
  t.insert(r, 1);
  CHECK(t.count(r, 0) == 1 && t.count(r, 1) == 1);
  t.increment(r);
  CHECK(t.sum(r) == 3 && t.count(r, 2) == 1);
  CHECK(t.erase(r, 1) && !t.erase(r, 1) && t.count(r, 2) == 1);
  for (u64 x : {0ULL, 1ULL, 1ULL}) t.insert(w, x);
  t.increment(w);
  CHECK(t.sum(w) == 1);
  t.merge(r, w);
  CHECK(!w && t.sum(r) == 3 && t.count(r, 2) == 3);
  // 回收首对后，内部的第 0 个槽可以是最高分叉的真儿子。
  CarryTrie<64> first;
  int a0 = 0, b0 = 0;
  u64 hi = 1ULL << 63;
  first.insert(a0, ~0ULL);
  first.insert(b0, hi - 1);
  first.insert(b0, hi - 1);
  first.merge(b0, a0);
  CHECK(!a0 && first.tr.size() == 4);
  CHECK(first.count(b0, hi - 1) == 2 && first.count(b0, ~0ULL) == 1);
  first.increment(b0);
  CHECK(first.count(b0, 0) == 1 && first.count(b0, hi) == 2 && first.sum(b0) == 0);
  CHECK(first.erase(b0, 0) && first.erase(b0, hi) && first.sum(b0) == hi);
  CHECK(first.erase(b0, hi) && !b0);
  CarryTrie<64> big;
  int x = 0, y = 0;
  for (int i = 0; i < 1024; ++i)
  {
    big.insert(x, i);
    big.insert(y, (1ULL << 63) + i);
  }
  big.merge(x, y);
  CHECK(!y && !big.sum(x));
  CHECK(big.tr.size() == 4096);
  CHECK(subtree_distance_xor({0}, {0}) == vector<u64>{0});
  CHECK(subtree_distance_xor({0, 0}, {1, 9}) == vector<u64>({0, 9}));
  CHECK(subtree_distance_xor({0, 2, 0}, {9, ~0ULL, 4}) == vector<u64>({0, ~0ULL, 4}));
  stress("neighbors_and_distances",
         [](mt19937_64& rng)
         {
           int n = rnd(rng, 1, 80);
           vector<int> p(n + 1), order(n);
           iota(order.begin(), order.end(), 1);
           shuffle(order.begin(), order.end(), rng);
           vector<vector<int>> g(n + 1);
           for (int i = 1; i < n; i++)
           {
             int v = order[i], u = order[rng() % 2 ? 0 : rng() % i];
             p[v] = u;
             g[u].push_back(v);
             g[v].push_back(u);
           }
           vector<u64> a(n + 1), want(n + 1);
           for (auto& v : a) v = rng() % 3 ? rng() : ~0ULL;
           for (int i = 1; i <= n; i++)
           {
             auto x = a[i];
             for (int u = i; u; u = p[u]) want[u] ^= x++;
           }
           CHECK(subtree_distance_xor(p, a) == want);
           NeighborhoodXor<> t(g, a, order[0]);
           for (int j = 0; j < 50; j++)
           {
             int u = j % 4 ? rnd(rng, 1, n) : order[0];
             if (j % 3)
             {
               t.increment_neighbors(u);
               for (int v : g[u]) a[v]++;
             }
             else
             {
               u64 z = rng();
               t.add(u, z);
               a[u] += z;
             }
             for (int x = 1; x <= n; x++)
             {
               u64 s = 0;
               for (int v : g[x]) s ^= a[v];
               CHECK(t.value(x) == a[x] && t.query(x) == s);
             }
           }
         });
}
