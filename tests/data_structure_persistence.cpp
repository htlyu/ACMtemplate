#include "tests/test.hpp"
#include "algo/data_structure/persistent_range_add.hpp"
#include "algo/data_structure/persistent_kth.hpp"
#include "algo/data_structure/persistent_mex.hpp"

void test()
{
  // 在 0 出现时整批补入，覆盖整棵空子树、翻倍和最大返回值。
  for (int n : {1, 2, 3, 31, 32, 33, 4095, 4096, 4097, 1000003})
  {
    vector<int> a(n + 1);
    for (int i = 1; i <= n; ++i) a[i] = n - i;
    PersistentMex t(a);
    for (int i = 1; i <= n; i += max(1LL, n / 20000))
    {
      CHECK(t.query(i, n) == n + 1 - i);
      if (i < n) CHECK(t.query(i, n - 1) == 0);
    }
  }
  for (int n = 1, k = 1; n <= 7; ++n, k *= 4)
  {
    for (int code = 0; code < 4 * k; ++code)
    {
      vector<int> a(n + 1);
      for (int x = code, i = 1; i <= n; ++i, x /= 4) a[i] = x % 4;
      PersistentMex t(a);
      for (int i = 1; i <= n; ++i)
      {
        int seen = 0;
        for (int j = i; j <= n; ++j)
        {
          seen |= 1LL << a[j];
          CHECK(t.query(i, j) == countr_one((u64)seen));
        }
      }
    }
  }
  PersistentRangeAdd empty(vector<int>{});
  CHECK(empty.tr.size() == 1);
  {
    // 一次更新跨越多段，同一段反复加，中间夹很多次加 0。
    const int big = 1000000000;
    PersistentRangeAdd t(256);
    int x = t.add(0, 2, 255, big), y = t.add(x, 2, 255, big);
    int z = y;
    for (int i = 0; i < 2000; ++i) z = t.add(z, 1, 256, 0);
    CHECK(t.sum(x, 1, 256) == big * 254);
    CHECK(t.sum(z, 2, 255) == big * 508);
    CHECK(t.sum(t.add(z, 2, 255, -big - 1), 1, 256) == (big - 1) * 254);
    CHECK(!t.sum(0, 2, 255) && !t.sum(z, 256, 256));
  }
  {
    int n = (1LL << 30) - 1, b = 1LL << 29;
    PersistentRangeAdd tree(n);
    int v = tree.add(0, 1, n, n);
    v = tree.add(v, b + 1, n, -n);
    for (int k = b; k >= b / 4; k /= 2)
      for (int l = 1; l <= b; l += k) v = tree.add(v, l, l + k - 1, n);
    int answer = n * b * 4;
    CHECK(tree.sum(v, 1, n) == answer);
    CHECK(tree.sum(v, 1, n - 1) == answer);
    CHECK(tree.sum(v, n, n) == 0);
  }
  // 祖先标记与子树内的增量符号相反，查询要把两边都算上。
  for (int a : {(1LL << 30) - 1, 1 - (1LL << 30)})
  {
    int n = (1LL << 30) - 1, b = 1LL << 29;
    PersistentRangeAdd tree(n);
    int v = tree.add(0, 1, n, -a);
    for (int k = b; k >= b / 16; k /= 2)
      for (int l = 1; l <= b; l += k) v = tree.add(v, l, l + k - 1, a);
    CHECK(tree.sum(v, 1, b) == a * b * 4);
    CHECK(tree.sum(v, 1, n) == a * (3 * b + 1));
  }
  // 初值与加数符号相反，检查旧根和分叉。
  for (int x : {1000000000, -1000000000, 999999999, 1})
  {
    int y = x > 0 ? -1000000000 : 1000000000;
    PersistentRangeAdd tree({0, y, y});
    int a = tree.add(0, 1, 2, x), b = tree.add(a, 1, 2, x), c = tree.add(b, 1, 1, y);
    int e = tree.add(a, 2, 2, y);
    int value = x * 2 + y;
    CHECK(tree.sum(b, 1, 1) == value);
    CHECK(tree.sum(c, 1, 2) == value * 2 + y);
    CHECK(tree.sum(a, 2, 2) == y + x);
    CHECK(tree.sum(e, 2, 2) == y * 2 + x);
    CHECK(tree.sum(0, 1, 2) == y * 2);
  }
  stress("historical_sums",
         [&](mt19937_64& rng)
         {
           int n = rnd(rng, 1, 40);
           vector<int> a(n + 1);
           for (auto& x : a) x = rnd(rng, -1000000000, 1000000000);
           record_case(n, a);
           PersistentRangeAdd tree(a);
           vector<vector<int>> saved(1, a);
           a.clear();
           for (int i = 1; i <= 70; ++i)
           {
             int old = rnd(rng, 0, i - 1);
             int l = rnd(rng, 1, n), r = rnd(rng, l, n);
             int v = rnd(rng, -4, 4) * 250000000;
             CHECK(tree.add(old, l, r, v) == i);
             saved.push_back(saved[old]);
             for (int j = l; j <= r; ++j) saved.back()[j] += v;
             auto size = tree.tr.size();
             for (int t : {i, old, rnd(rng, 0, i)})
             {
               int a = rnd(rng, 1, n), b = rnd(rng, a, n);
               int sum = 0;
               for (int j = a; j <= b; ++j) sum += saved[t][j];
               CHECK(tree.sum(t, a, b) == sum);
             }
             CHECK(tree.tr.size() == size);
           }
         });
  stress("historical_sparse",
         [&](mt19937_64& rng)
         {
           int n = 1000000000;
           PersistentRangeAdd tree(n);
           using Op = array<int, 3>;
           vector<vector<Op>> history(1);
           auto interval = [&]
           {
             int l = rnd(rng, 1, n), r = rnd(rng, 1, n);
             if (l > r) swap(l, r);
             if (rnd(rng, 0, 3) == 0) l = 1;
             if (rnd(rng, 0, 3) == 0) r = n;
             if (rnd(rng, 0, 3) == 0) l = r;
             return pair{l, r};
           };
           for (int i = 1; i <= 24; ++i)
           {
             int t = rnd(rng, 0, i - 1);
             auto [l, r] = interval();
             int v = rnd(rng, -1000000, 1000000);
             CHECK(tree.add(t, l, r, v) == i);
             history.push_back(history[t]);
             history.back().push_back({l, r, v});
             auto [x, y] = interval();
             for (int id : {i, rnd(rng, 0, i)})
             {
               int expected = 0;
               for (auto [a, b, value] : history[id])
                 expected += value * max(0LL, min(b, y) - max(a, x) + 1);
               CHECK(tree.sum(id, x, y) == expected);
             }
           }
         });
  // 不同值的个数在 2 的幂两侧，所有数都小于 x 时要数出整段长度。
  for (int m : {1, 2, 3, 4, 5, 63, 64, 65, 128})
  {
    vector<int> a(2 * m + 1);
    for (int i = 1; i <= 2 * m; ++i) a[i] = (i - 1) % m + 1;
    PersistentKth t(a, true);
    for (int x = 0; x <= m + 2; ++x)
    {
      int less = clamp(x - 1, 0LL, m);
      CHECK(t.count_less(1, m, x) == less && t.count_less(1, 2 * m, x) == 2 * less);
      if (less) CHECK(t.kth(1, 2 * m, 2 * less) == less);
    }
    CHECK(t.top_sum(1, m, m) == m * (m + 1) / 2);
  }
  stress("interval_order",
         [&](mt19937_64& rng)
         {
           int n = rnd(rng, 1, 145), m = rnd(rng, 1, n);
           vector<int> a(n + 1);
           for (auto& x : a)
           {
             x = rnd(rng, 0, m + 1);
             if (x == 0) x = -1000000000;
             if (x > m) x = 1000000000;
           }
           record_case(n, a);
           auto source = a;
           PersistentKth t(source, true), compact(source);
           source.clear();
           CHECK(compact.sums.empty());
           for (int q = 0; q < 35; ++q)
           {
             int l = rnd(rng, 1, n), r = rnd(rng, l, n), k = rnd(rng, 1, r - l + 1);
             vector<int> v(a.begin() + l, a.begin() + r + 1);
             ranges::sort(v);
             CHECK(t.kth(l, r, k) == v[k - 1] && compact.kth(l, r, k) == v[k - 1]);
             for (int x : {LLONG_MIN, LLONG_MAX, v[k - 1], rnd(rng, 0, m + 1)})
             {
               int s = ranges::count_if(v, [&](int y) { return y < x; });
               CHECK(t.count_less(l, r, x) == s);
               CHECK(compact.count_less(l, r, x) == s);
             }
             int sum = 0;
             for (int i = 0; i < k; ++i) sum += v[ssize(v) - 1 - i];
             CHECK(t.top_sum(l, r, k) == sum && t.top_sum(l, r, 0) == 0);
           }
         });
  stress("interval_mex",
         [&](mt19937_64& rng)
         {
           int n = rnd(rng, 1, 160), m = rnd(rng, 0, n);
           vector<int> a(n + 1, -1000000000);
           for (int i = 1; i <= m; ++i) a[i] = i - 1;
           for (int i = m + 1; i <= n; ++i)
           {
             int x = rnd(rng, -1, n + 1);
             a[i] = x < 0 ? -1000000000 : x == m ? 1000000000 : x;
           }
           shuffle(a.begin() + 1, a.end(), rng);
           record_case(n, m, a);
           PersistentMex t(a);
           CHECK(t.query(1, n) == m);
           for (int q = 0; q < 60; ++q)
           {
             int l = rnd(rng, 1, n), r = rnd(rng, l, n);
             vector<char> seen(r - l + 2);
             for (int i = l; i <= r; ++i)
               if (0 <= a[i] && a[i] < ssize(seen)) seen[a[i]] = 1;
             CHECK(t.query(l, r) == find(seen.begin(), seen.end(), 0) - seen.begin());
           }
         });
}
