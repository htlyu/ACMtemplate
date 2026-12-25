#include "tests/test.hpp"
#include "algo/data_structure/fenwick_segment_tree.hpp"

void test()
{
  // 空数组能建，单个数能查能改。
  FenwickSegmentTree empty({0}, 0, 0);
  FenwickSegmentTree one({0, 5}, 5, 5);
  CHECK(one.kth(1, 1, 1) == 5);
  one.set(1, 5);
  CHECK(one.kth(1, 1, 1) == 5 && one.count_less(1, 1, 5) == 0);

  // 全部相同，再改出一个相邻的值，此时要一路开点到底。
  FenwickSegmentTree same(vector<int>(101, 7), -1e9, 1e9);
  CHECK(same.t.size() == 101 && same.kth(1, 100, 100) == 7);
  same.set(50, 8);
  CHECK(same.kth(1, 100, 100) == 8 && same.kth(1, 100, 99) == 7);
  CHECK(same.count_less(1, 49, 8) == 49 && same.count_less(50, 50, 8) == 0);

  stress("data_structure_fenwick_segment_tree",
         [](mt19937_64& rng)
         {
           // 值域从只有一个数到正负二十亿，都要对。
           int n = rnd(rng, 1, 40),
               w = array{0, 1, 5, 100, 1000000000, 2000000000}[rnd(rng, 0, 5)];
           int lo = rnd(rng, 0, 1) ? -w : 0, hi = w;
           vector<int> a(n + 1);
           for (int i = 1; i <= n; ++i) a[i] = rnd(rng, lo, hi);
           record_case(lo, hi, a);
           FenwickSegmentTree t(a, lo, hi);
           for (int q = 0; q < 60; ++q)
           {
             int l = rnd(rng, 1, n), r = rnd(rng, l, n);
             if (rnd(rng, 0, 1))
             {
               // 有时改成别处已有的值，制造重复。
               int x = rnd(rng, 0, 2) ? rnd(rng, lo, hi) : a[r];
               record_case('C', l, x);
               t.set(l, a[l] = x);
             }
             vector<int> b(a.begin() + l, a.begin() + r + 1);
             ranges::sort(b);
             int k = rnd(rng, 1, r - l + 1), x = rnd(rng, lo - 1, hi + 1);
             record_case('Q', l, r, k, x);
             CHECK(t.kth(l, r, k) == b[k - 1]);
             CHECK(t.count_less(l, r, x) == ranges::lower_bound(b, x) - b.begin());
             CHECK(t.count_less(l, r, a[l]) == ranges::lower_bound(b, a[l]) - b.begin());
           }
         });
}
