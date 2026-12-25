#include "tests/test.hpp"
#include "algo/data_structure/sparse_table.hpp"
#include "algo/data_structure/block_rmq.hpp"
#include "algo/data_structure/erasable_heap.hpp"
#include "algo/data_structure/hash_table.hpp"
#include "algo/data_structure/next_greater.hpp"
#include "algo/data_structure/sliding_window.hpp"
#include "algo/data_structure/sliding_window_2d.hpp"
#include "algo/data_structure/sparse_table_2d.hpp"

void test()
{
  // 回归：先求最小值再求最大值，不能沿用前一轮队列的头尾。
  vector<int> a{0, 4, 1, 3, 2, 5};
  CHECK(window_extreme(a, 2, true) == vector<int>({0, 1, 1, 2, 2}));
  CHECK(window_extreme(a, 2, false) == vector<int>({0, 4, 3, 3, 5}));
  // 若先处理第 3 行，再处理第 1 行，会污染第 2 行。
  auto narrow = window_extreme_2d({{}, {0, 5}, {0, 4}, {0, 1}, {0, 3}}, 2, 1, true);
  CHECK(narrow[1][1] == 4 && narrow[2][1] == 1 && narrow[3][1] == 1);
  CHECK(next_greater({}).empty());
  SparseTable empty;
  SparseTable2D grid({});
  BlockRmq blocks({});
  for (int n : {1, 2, 63, 64, 65, 127, 128, 129, 193})
  {
    vector<int> v(n + 1);
    iota(v.begin(), v.end(), 0LL);
    v[1] = LLONG_MIN;
    v[n] = LLONG_MAX;
    BlockRmq q(v);
    for (int l = 1; l <= n; ++l)
      for (int r = l; r <= n; ++r) CHECK(q.query(l, r) == v[l]);
  }
  CHECK(SparseTable2D({{}, {0, LLONG_MIN, LLONG_MAX}}).query(1, 1, 1, 2) == LLONG_MAX);

  stress("static_rmq_stack_window",
         [&](mt19937_64& rng)
         {
           int n = rnd(rng, 1, 300), k = rnd(rng, 1, n);
           record_case(n, k);
           vector<int> a(n + 1);
           for (int i = 1; i <= n; ++i) a[i] = rnd(rng, -10, 10);
           SparseTable high(a), low(a, true);
           BlockRmq q(a);
           auto next = next_greater(a);
           for (int t = 0; t < 80; ++t)
           {
             int l = rnd(rng, 1, n), r = rnd(rng, l, n);
             int mn = l, mx = l;
             for (int i = l; i <= r; ++i)
             {
               if (a[i] <= a[mn]) mn = i;
               if (a[i] >= a[mx]) mx = i;
             }
             CHECK(high.query(l, r) == a[mx] && high.arg_query(l, r) == mx);
             CHECK(low.query(l, r) == a[mn] && low.arg_query(l, r) == mn);
             CHECK(q.query(l, r) == a[mn]);
           }
           vector<int> minima(1), maxima(1);
           for (int i = 1; i <= n; ++i)
           {
             int j = i + 1;
             while (j <= n && a[j] <= a[i]) ++j;
             CHECK(next[i] == (j > n ? 0 : j));
             if (i + k - 1 <= n)
             {
               auto [mn, mx] = minmax_element(a.begin() + i, a.begin() + i + k);
               minima.push_back(*mn);
               maxima.push_back(*mx);
             }
           }
           CHECK(window_extreme(a, k, true) == minima);
           CHECK(window_extreme(a, k, false) == maxima);
         });

  stress("static_grid_rmq_window",
         [&](mt19937_64& rng)
         {
           int n = rnd(rng, 1, 22), m = rnd(rng, 1, 22);
           int h = rnd(rng, 1, n), w = rnd(rng, 1, m);
           record_case(n, m, h, w);
           vector<vector<int>> a(n + 1, vector<int>(m + 1));
           for (int i = 1; i <= n; ++i)
             for (int j = 1; j <= m; ++j)
               a[i][j] = rnd(rng, -10000000000LL, 10000000000LL);
           SparseTable2D q(a);
           auto low = window_extreme_2d(a, h, w, true),
                high = window_extreme_2d(a, h, w, false);
           for (int x = 1; x + h - 1 <= n; ++x)
             for (int y = 1; y + w - 1 <= m; ++y)
             {
               int mn = LLONG_MAX, mx = LLONG_MIN;
               for (int i = x; i < x + h; ++i)
                 for (int j = y; j < y + w; ++j)
                 {
                   mn = min(mn, a[i][j]);
                   mx = max(mx, a[i][j]);
                 }
               CHECK(q.query(x, y, x + h - 1, y + w - 1) == mx);
               CHECK(high[x][y] == mx && low[x][y] == mn);
             }
         });

  stress("erasable_heap",
         [&](mt19937_64& rng)
         {
           ErasableHeap heap;
           multiset<int> s;
           CHECK(!heap.top() && !heap.pop());
           for (int t = 0; t < 150; ++t)
           {
             int op = rnd(rng, 0, 3);
             if (op <= 1 || s.empty())
             {
               int x = rnd(rng, -5, 5);
               heap.push(x);
               s.insert(x);
             }
             else if (op == 2)
             {
               auto it = next(s.begin(), rnd(rng, 0, s.size() - 1));
               heap.erase(*it);
               s.erase(it);
             }
             else
             {
               CHECK(heap.pop() == *s.rbegin());
               s.erase(prev(s.end()));
             }
             CHECK(heap.size() == static_cast<int>(s.size()));
             CHECK(heap.top() == (s.empty() ? nullopt : optional<int>(*s.rbegin())));
           }
         });

  stress("hash_chain",
         [&](mt19937_64& rng)
         {
           HashTable table(rnd(rng, 1, 7));
           map<u64, int> ref;
           table[ULLONG_MAX] = 5;
           ref[ULLONG_MAX] = 5;
           for (int t = 0; t < 120; ++t)
           {
             u64 x = rnd(rng, -20, 20);
             if (rnd(rng, 0, 20) == 0)
             {
               table.clear();
               ref.clear();
             }
             else if (rng() & 1)
             {
               int d = rnd(rng, -5, 5);
               table[x] += d;
               ref[x] += d;
             }
             CHECK(table.contains(x) == ref.contains(x));
             CHECK(table.get(x) == (ref.contains(x) ? ref.at(x) : 0));
             CHECK(table.nodes.size() == ref.size() + 1);
           }
         });
}
