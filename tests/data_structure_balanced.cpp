#include "tests/test.hpp"
#include "algo/data_structure/splay_sequence.hpp"
#include "algo/data_structure/ordered_treap.hpp"
#include "algo/data_structure/sequence_treap.hpp"

void test()
{
  OrderedTreap extremes(1);
  CHECK(!extremes.kth(1) && !extremes.erase(2));
  extremes.insert(-inf);
  extremes.insert(inf);
  extremes.insert(-inf);
  CHECK(extremes.rank(-inf) == 1 && extremes.rank(inf) == 3);
  CHECK(extremes.successor(-inf) == inf && !extremes.successor(inf));
  CHECK(!extremes.predecessor(-inf) && extremes.predecessor(inf) == -inf);
  CHECK(extremes.erase(-inf) && extremes.kth(1) == -inf);
  extremes.subtract_ge(inf);
  CHECK(extremes.kth(2) == 0);
  CHECK(SplaySequence({}).values() == vector<int>{0});
  {
    vector<int> a(100001);
    iota(a.begin(), a.end(), 0LL);
    SplaySequence tree(a);
    tree.reverse(1, 100000);
    reverse(a.begin() + 1, a.end());
    for (int i = 1; i <= 100000; ++i) CHECK(tree.at(i) == a[i]);
    CHECK(tree.values() == a);
  }
  stress("splay_reverse",
         [&](mt19937_64& rng)
         {
           int n = rnd(rng, 1, 100);
           record_case(n);
           vector<int> a(n + 1);
           for (int i = 1; i <= n; ++i) a[i] = rnd(rng, -10, 10);
           SplaySequence tree(a);
           for (int t = 0; t < 100; ++t)
           {
             int l = rnd(rng, 1, n), r = rnd(rng, l, n);
             tree.reverse(l, r);
             reverse(a.begin() + l, a.begin() + r + 1);
             int i = rnd(rng, 1, n);
             CHECK(tree.at(i) == a[i]);
             if (t % 17 == 0) CHECK(tree.values() == a);
           }
           CHECK(tree.values() == a);
         });

  stress("ordered_treap",
         [&](mt19937_64& rng)
         {
           OrderedTreap tree(rng());
           multiset<int> values;
           for (int op = 0; op < 160; ++op)
           {
             int x = rnd(rng, -12, 12);
             if (rng() % 3 == 0)
             {
               auto i = values.find(x);
               CHECK(tree.erase(x) == (i != values.end()));
               if (i != values.end()) values.erase(i);
             }
             else
             {
               tree.insert(x);
               values.insert(x);
             }
             CHECK(tree.size() == static_cast<int>(values.size()));
             auto lo = values.lower_bound(x), hi = values.upper_bound(x);
             CHECK(tree.rank(x) == distance(values.begin(), lo) + 1);
             CHECK(tree.predecessor(x) ==
                   (lo == values.begin() ? nullopt : optional<int>(*prev(lo))));
             CHECK(tree.successor(x) ==
                   (hi == values.end() ? nullopt : optional<int>(*hi)));
             int k = rnd(rng, 0, tree.size() + 1);
             if (k && k <= tree.size())
               CHECK(tree.kth(k) == *next(values.begin(), k - 1));
             else CHECK(!tree.kth(k));
           }
         });

  stress("treap_subtraction",
         [&](mt19937_64& rng)
         {
           int n = rnd(rng, 1, 60);
           record_case(n);
           OrderedTreap tree(rng());
           vector<int> a(n + 1), count(n + 1);
           for (int i = 1; i <= n; ++i)
           {
             a[i] = rnd(rng, 0, 1000);
             CHECK(tree.insert(a[i]) == i);
           }
           for (int t = 0; t < 60; ++t)
           {
             int c = rnd(rng, 0, 100);
             tree.subtract_ge(c);
             for (int i = 1; i <= n; ++i)
               if (a[i] >= c) a[i] -= c, ++count[i];
             CHECK(tree.size() == n);
             CHECK(tree.rank(c) ==
                   count_if(a.begin() + 1, a.end(), [&](int x) { return x < c; }) + 1);
           }
           CHECK(tree.subtraction_counts() == count);
           sort(a.begin() + 1, a.end());
           for (int i = 1; i <= n; ++i) CHECK(tree.kth(i) == a[i]);
         });

  stress("sequence_treap",
         [&](mt19937_64& rng)
         {
           int n = rnd(rng, 0, 40);
           record_case(n);
           vector<int> a(n + 1), ids(n + 1);
           for (int i = 1; i <= n; ++i) a[i] = rnd(rng, -20, 0), ids[i] = i;
           SequenceTreap<> tree(a, 0, rng());
           for (int t = 0; t < 100; ++t)
           {
             int op = rnd(rng, 0, 7), v = rnd(rng, -20, 20);
             if (!n || op == 0)
             {
               int i = rnd(rng, 1, n + 1);
               int id = tree.insert(i, v);
               a.insert(a.begin() + i, v);
               ids.insert(ids.begin() + i, id);
               ++n;
             }
             else
             {
               int l = rnd(rng, 1, n), r = rnd(rng, l, n);
               if (op == 1)
               {
                 int id = ids[l];
                 tree.erase(l);
                 a.erase(a.begin() + l);
                 ids.erase(ids.begin() + l);
                 CHECK(tree.position(id) == 0);
                 --n;
               }
               else if (op == 2)
               {
                 tree.set(l, v);
                 a[l] = v;
               }
               else if (op == 3 || op == 4)
               {
                 tree.reverse(l, r);
                 reverse(a.begin() + l, a.begin() + r + 1);
                 reverse(ids.begin() + l, ids.begin() + r + 1);
               }
               else if (op == 5 || op == 6)
               {
                 tree.add(l, r, v);
                 for (int i = l; i <= r; ++i) a[i] += v;
               }
               else
               {
                 CHECK(tree.maximum(l, r) ==
                       *max_element(a.begin() + l, a.begin() + r + 1));
                 CHECK(tree.weighted_sum(l, r) ==
                       accumulate(a.begin() + l, a.begin() + r + 1, 0LL));
               }
             }
             CHECK(tree.size() == n);
             if (n)
             {
               int i = rnd(rng, 1, n);
               CHECK(tree.position(ids[i]) == i);
               CHECK(tree.at(i) == a[i]);
             }
           }
           for (int i = 1; i <= n; ++i)
             CHECK(tree.position(ids[i]) == i && tree.at(i) == a[i]);
         });

  stress("weighted_treap",
         [&](mt19937_64& rng)
         {
           int n = rnd(rng, 0, 15);
           int mod = array<int, 4>{0, 1, 1000000007, 2000000000}[rng() % 4];
           record_case(n, mod);
           vector<int> a(n + 1);
           auto value = [&]()
           { return mod ? rnd(rng, -1000000000, 1000000000) : rnd(rng, -15, 15); };
           for (int i = 1; i <= n; ++i) a[i] = value();
           SequenceTreap<10> t(a, mod, rng());
           for (int step = 0; step < 40; ++step)
           {
             int op = rnd(rng, 0, 5);
             if (!n || op == 0)
             {
               int i = rnd(rng, 1, n + 1), v = value();
               t.insert(i, v);
               a.insert(a.begin() + i, v);
               ++n;
             }
             else if (op == 1)
             {
               int i = rnd(rng, 1, n);
               t.erase(i);
               a.erase(a.begin() + i);
               --n;
             }
             else if (op == 2)
             {
               int i = rnd(rng, 1, n);
               t.set(i, a[i] = value());
             }
             else
             {
               int l = rnd(rng, 1, n), r = rnd(rng, l, n), k = rnd(rng, 0, 10);
               i128 sum = 0;
               for (int i = l; i <= r; ++i)
               {
                 i128 v = a[i];
                 for (int j = 0; j < k; ++j)
                 {
                   v *= i - l + 1;
                   if (mod) v %= mod;
                 }
                 sum += v;
               }
               if (mod) sum = (sum % mod + mod) % mod;
               CHECK(t.weighted_sum(l, r, k) == sum);
             }
             CHECK(t.size() == n);
           }
         });
}
