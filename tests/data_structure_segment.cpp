#include "tests/test.hpp"
#include "algo/data_structure/binary_assign_tree.hpp"
#include "algo/data_structure/persistent_kth.hpp"
#include "algo/data_structure/persistent_mex.hpp"
#include "algo/data_structure/persistent_range_add.hpp"
#include "algo/data_structure/range_add_tree.hpp"

void test()
{
  // 回归：路径与叶子均须计数，重复的 7 应占两个名次。
  PersistentKth kth({0, 7, 3, 7, 5}, true);
  CHECK(kth.kth(1, 4, 1) == 3);
  CHECK(kth.kth(1, 4, 3) == 7);
  CHECK(kth.kth(2, 4, 2) == 5);
  CHECK(kth.top_sum(1, 4, 2) == 14);
  PersistentKth ties({0, 1, 1, 1});
  CHECK(ties.kth(2, 3, 2) == 1 && ties.sums.empty());
  PersistentKth wide({0, 1000000000, -1000000000, 1000000000}, true);
  CHECK(wide.top_sum(1, 3, 2) == 2000000000);
  CHECK(wide.kth(1, 3, 1) == -1000000000);
  CHECK(PersistentMex({0, 0, 1, 2, 3}).query(1, 4) == 4);
  PersistentKth empty({});
  PersistentMex no_values({});
  RangeAddTree big({0, 1000000000, 1000000000});
  CHECK(big.sum(1, 2) == 2000000000);
  big.set(1, -1000000001);
  CHECK(big.sum(1, 2) == -1);
  const int bits = 1000000000000000000;
  BinaryAssignTree bin(bits);
  bin.assign(2, bits - 1, 0);
  CHECK(bin.total() == 2 && bin.sum(2, bits) == 1);
  bin.assign(1, bits, 0);
  CHECK(bin.total() == 0);
  const int len = 1000000000;
  PersistentRangeAdd sparse(len);
  int v = sparse.add(0, 1, len, len);
  CHECK(sparse.sum(v, 1, len) == len * len);
  int w = sparse.add(v, len, len, -1);
  CHECK(sparse.sum(v, len, len) == len);
  CHECK(sparse.sum(w, len, len) == len - 1);

  stress("range_add_tree",
         [&](mt19937_64& rng)
         {
           int n = rnd(rng, 1, 50);
           record_case(n);
           vector<int> a(n + 1);
           for (int i = 1; i <= n; ++i) a[i] = rnd(rng, 0, 5);
           RangeAddTree tree(a);
           for (int t = 0; t < 100; ++t)
           {
             int l = rnd(rng, 1, n), r = rnd(rng, l, n);
             int op = rnd(rng, 0, 3);
             if (op == 0)
             {
               tree.set(l, a[l] = rnd(rng, 0, 20));
             }
             else if (op == 1)
             {
               int mn = *min_element(a.begin() + l, a.begin() + r + 1);
               int d = rnd(rng, -mn, 5);
               tree.add(l, r, d);
               for (int i = l; i <= r; ++i) a[i] += d;
             }
             else
             {
               int sum = accumulate(a.begin() + l, a.begin() + r + 1, 0LL);
               CHECK(tree.sum(l, r) == sum);
               CHECK(tree.maximum(l, r) ==
                     *max_element(a.begin() + l, a.begin() + r + 1));
               int budget = rnd(rng, -1, sum + 2);
               int right = l - 1, used = 0;
               while (right < r && used + a[right + 1] <= budget) used += a[++right];
               CHECK(tree.max_right(l, r, budget) == right);
             }
           }
         });

  stress("binary_assign",
         [&](mt19937_64& rng)
         {
           int n = rnd(rng, 1, 60), initial = rng() & 1;
           record_case(n, initial);
           BinaryAssignTree tree(n, initial);
           vector<int> a(n + 1, initial);
           for (int t = 0; t < 100; ++t)
           {
             int l = rnd(rng, 1, n), r = rnd(rng, l, n);
             if (rng() & 1)
             {
               int value = rng() & 1;
               tree.assign(l, r, value);
               fill(a.begin() + l, a.begin() + r + 1, value);
               CHECK(tree.total() == accumulate(a.begin() + 1, a.end(), 0LL));
             }
             else
             {
               CHECK(tree.sum(l, r) == accumulate(a.begin() + l, a.begin() + r + 1, 0LL));
             }
           }
         });

  stress("persistent_range_add",
         [&](mt19937_64& rng)
         {
           int n = rnd(rng, 1, 35);
           record_case(n);
           vector<vector<int>> versions(1, vector<int>(n + 1));
           bool initial = rng() & 1;
           if (initial)
             for (int i = 1; i <= n; ++i) versions[0][i] = rnd(rng, -20, 20);
           auto tree = initial ? PersistentRangeAdd(versions[0]) : PersistentRangeAdd(n);
           for (int t = 0; t < 100; ++t)
           {
             int l = rnd(rng, 1, n), r = rnd(rng, l, n);
             int old = rnd(rng, 0, versions.size() - 1);
             if (rng() & 1)
             {
               int d = rnd(rng, -100, 100);
               int id = tree.add(old, l, r, d);
               CHECK(id == static_cast<int>(versions.size()));
               versions.push_back(versions[old]);
               for (int i = l; i <= r; ++i) versions[id][i] += d;
             }
             else
             {
               auto& a = versions[old];
               auto sz = tree.tr.size();
               CHECK(tree.sum(old, l, r) ==
                     accumulate(a.begin() + l, a.begin() + r + 1, 0LL));
               CHECK(tree.tr.size() == sz);
             }
           }
         });

  stress("persistent_kth_mex",
         [&](mt19937_64& rng)
         {
           int n = rnd(rng, 1, 60);
           record_case(n);
           vector<int> a(n + 1);
           for (int i = 1; i <= n; ++i) a[i] = rnd(rng, -3, 8);
           PersistentKth kth(a, true), compact(a);
           PersistentMex mex(a);
           for (int t = 0; t < 50; ++t)
           {
             int l = rnd(rng, 1, n), r = rnd(rng, l, n), k = rnd(rng, 1, r - l + 1);
             vector<int> sorted(a.begin() + l, a.begin() + r + 1);
             sort(sorted.begin(), sorted.end());
             CHECK(kth.kth(l, r, k) == sorted[k - 1]);
             CHECK(compact.kth(l, r, k) == sorted[k - 1]);
             int threshold = rnd(rng, -8, 12);
             CHECK(kth.count_less(l, r, threshold) ==
                   lower_bound(sorted.begin(), sorted.end(), threshold) - sorted.begin());
             CHECK(kth.top_sum(l, r, k) ==
                   accumulate(sorted.end() - k, sorted.end(), 0LL));
             CHECK(kth.top_sum(l, r, 0) == 0);
             int x = 0;
             for (int v : sorted)
               if (v == x) ++x;
             CHECK(mex.query(l, r) == x);
           }
         });
}
