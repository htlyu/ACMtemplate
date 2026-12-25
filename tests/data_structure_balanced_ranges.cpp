#include "tests/test.hpp"
#include "algo/data_structure/range_add_tree.hpp"
#include "algo/data_structure/binary_assign_tree.hpp"

static void extremes()
{
  const int hi = 1000000000, lo = -hi - 1;
  RangeAddTree uneven(vector<int>(6));
  for (int i : {4, 5})
  {
    uneven.add(i, 5, lo);
    uneven.add(i, 5, -hi);
  }
  int width = hi - lo;
  CHECK(uneven.sum(5, 5) == -2 * width);
  CHECK(uneven.sum(1, 5) == -3 * width && uneven.maximum(1, 5) == 0);
  RangeAddTree empty({}), dummy({0});
  for (auto* p : {&empty, &dummy})
  {
    p->add(1, 0, hi);
    CHECK(p->sum(1, 0) == 0 && p->maximum(1, 0) == -inf);
    CHECK(p->max_right(1, 0, -1) == 0);
  }
  RangeAddTree below({0, lo, 0});
  below.add(1, 2, -1);
  below.set(2, 0);
  CHECK(below.sum(1, 2) == lo - 1);
  RangeAddTree low({0, lo, 0});
  low.add(1, 2, lo);
  low.set(2, -1);
  CHECK(low.sum(1, 2) == 2 * lo - 1);
  CHECK(low.maximum(1, 2) == -1);
  RangeAddTree none({}), tiny({0});
  RangeAddTree t({0, hi, lo, 0, hi, 0});
  CHECK(t.sum(1, 2) == -1 && t.maximum(2, 2) == lo);
  t.set(2, hi);
  CHECK(t.sum(1, 5) == 3 * hi);
  CHECK(t.max_right(2, 5, hi) == 3);
  t.add(1, 5, lo);
  t.set(1, hi);
  t.add(1, 5, 0);
  CHECK(t.maximum(1, 5) == hi && t.maximum(3, 3) == lo);
  t.set(2, lo);
  CHECK(t.sum(1, 5) == lo * 2 - 2);
  t.set(1, lo);
  t.add(1, 5, hi);
  t.add(1, 3, 1);
  CHECK(t.sum(1, 3) == 0);
  CHECK(t.max_right(1, 3, -1) == 0);
  CHECK(t.max_right(2, 3, 0) == 3);
  CHECK(t.max_right(2, 3, -1) == 1);
  // 父子分支一起消失后重建。曾有候选重复回收仍在使用的孩子。
  BinaryAssignTree a(3);
  a.assign(2, 2, 0);
  a.assign(1, 3, 0);
  for (int i = 0; i < 10000; ++i)
  {
    a.assign(2, 2, 1);
    CHECK(a.sum(1, 3) == 1 && a.sum(2, 2) == 1);
    a.assign(1, 3, 0);
    CHECK(!a.total());
  }
  CHECK(a.tr.size() <= 5);
  BinaryAssignTree t5(5);
  t5.assign(2, 2, 0);
  t5.assign(1, 5, 0);
  t5.assign(2, 2, 1);
  t5.assign(4, 4, 1);
  CHECK(t5.total() == 2 && t5.sum(1, 2) == 1 && t5.sum(3, 4) == 1);
  for (int i = 1; i <= 5; i++) CHECK(t5.sum(i, i) == (i % 2 == 0));
  const int bits = 1000000000000000000;
  BinaryAssignTree b(bits, 0);
  b.assign(1, bits, 1);
  b.assign(2, bits - 1, 0);
  b.assign(1, 1, 0);
  CHECK(b.total() == 1 && b.sum(bits, bits) == 1);
  b.assign(1, 2, 1);
  CHECK(b.total() == 3);
  b.assign(2, bits, 1);
  CHECK(b.total() == bits);
}
void test()
{
  extremes();
  stress("range_ends",
         [&](mt19937_64& rng)
         {
           const int hi = 1000000000;
           int n = rnd(rng, 1, 80), positive = rnd(rng, 0, 1);
           auto value = [&]
           {
             int v = rnd(rng, 0, 4);
             if (v == 0) return 0LL;
             if (v == 1) return hi;
             if (v == 2 && !positive) return -hi;
             return rnd(rng, positive ? 0 : -hi, hi);
           };
           vector<int> a(n + 1);
           for (auto& x : a) x = value();
           record_case(positive, a);
           auto copy = a;
           RangeAddTree t(copy);
           copy.clear();
           for (int q = 0; q < 80; ++q)
           {
             int l = rnd(rng, 1, n), r = rnd(rng, l, n);
             if (q % 9 == 0) l = 1, r = n;
             if (q % 4 == 1)
             {
               t.set(l, a[l] = value());
             }
             else
             {
               int v = value();
               for (int i = l; i <= r; ++i)
                 v = clamp(v, (positive ? 0 : -hi) - a[i], hi - a[i]);
               t.add(l, r, v);
               for (int i = l; i <= r; ++i) a[i] += v;
             }
             for (int z = 0; z < 2; ++z)
             {
               if (z) l = rnd(rng, 1, n), r = rnd(rng, l, n);
               int s = 0, x = -inf;
               for (int i = l; i <= r; ++i) s += a[i], x = max(x, a[i]);
               CHECK(t.sum(l, r) == s && t.maximum(l, r) == x);
               if (positive)
               {
                 int budget = q % 4 ? s * rnd(rng, 0, 10) / 10 : -1;
                 int j = l;
                 while (j <= r && a[j] <= budget) budget -= a[j++];
                 CHECK(t.max_right(l, r, q % 4 ? 0 : -1) ==
                       (q % 4 ? find_if(a.begin() + l, a.begin() + r + 1,
                                        [](int x) { return x; }) -
                                    a.begin() - 1
                              : l - 1));
                 int spent = accumulate(a.begin() + l, a.begin() + j, 0LL);
                 CHECK(t.max_right(l, r, budget + spent) == j - 1);
               }
             }
           }
         });
  stress("long_binary_assign",
         [&](mt19937_64& rng)
         {
           const int big = 1000000000000000000;
           int n = rnd(rng, 0, 1) ? big : rnd(rng, 1, 88), init = rnd(rng, 0, 1);
           vector<array<int, 3>> ops(65);
           vector<int> cuts{0, n};
           for (auto& [l, r, v] : ops)
           {
             l = rnd(rng, 1, n);
             r = rnd(rng, 1, n);
             if (l > r) swap(l, r);
             if (rnd(rng, 0, 3) == 0) l = 1;
             if (rnd(rng, 0, 3) == 0) r = n;
             if (rnd(rng, 0, 3) == 0) l = r;
             v = rnd(rng, 0, 1);
             cuts.push_back(l - 1);
             cuts.push_back(r);
           }
           record_case(n, init, ops);
           ranges::sort(cuts);
           cuts.erase(unique(cuts.begin(), cuts.end()), cuts.end());
           vector<int> bits(cuts.size(), init);
           BinaryAssignTree t(n, init);
           for (int q = 0; q < ssize(ops); ++q)
           {
             auto [l, r, v] = ops[q];
             t.assign(l, r, v);
             for (int i = 1; i < ssize(cuts); ++i)
               if (l <= cuts[i] && cuts[i] <= r) bits[i] = v;
             auto [x, y, ignored] = ops[rnd(rng, 0, ops.size() - 1)];
             CHECK(ssize(t.tr) <= 2 * (q + 1) + 1);
             int total = 0, inside = 0;
             for (int i = 1; i < ssize(cuts); ++i)
             {
               int len = bits[i] * (cuts[i] - cuts[i - 1]);
               total += len;
               if (x <= cuts[i] && cuts[i] <= y) inside += len;
             }
             auto size = t.tr.size();
             CHECK(t.total() == total && t.sum(x, y) == inside);
             CHECK(t.sum(l, r) == v * (r - l + 1));
             CHECK(t.tr.size() == size);
           }
         });
}
