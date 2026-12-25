#include "tests/test.hpp"
#include "algo/data_structure/next_greater.hpp"
#include "algo/data_structure/sliding_window.hpp"
#include "algo/data_structure/sliding_window_2d.hpp"
#include "algo/data_structure/erasable_heap.hpp"
#include "algo/data_structure/ranks.hpp"
#include "algo/data_structure/hash_table.hpp"

void test()
{
  auto sequence = [](const vector<int>& a)
  {
    int n = ssize(a) - 1;
    auto p = next_greater(a);
    auto range = dominate_range(a);
    Ranks r(a);
    CHECK(p.size() == a.size() && r.id.size() == a.size());
    CHECK(range.size() == a.size());
    if (n < 0)
    {
      CHECK(r.size() == 0 && r.value.empty());
      return;
    }
    vector<int> v = a;
    sort(v.begin() + 1, v.end());
    v.erase(unique(v.begin() + 1, v.end()), v.end());
    CHECK(r.value == v && r.size() + 1 == ssize(v));
    CHECK(!p[0] && !r.id[0]);
    for (int i = 1; i <= n; ++i)
    {
      int j = i + 1;
      while (j <= n && a[j] <= a[i]) ++j;
      CHECK(p[i] == (j > n ? 0 : j));
      // 左边碰到相等的就停，右边碰到相等的继续。
      int k = i - 1;
      while (k && a[k] < a[i]) --k;
      CHECK(range[i] == array{k + 1, j - 1});
      CHECK(1 <= r.id[i] && r.id[i] <= r.size() && v[r.id[i]] == a[i]);
    }
    for (int k = 1; k <= n; ++k)
      for (bool low : {true, false})
      {
        vector<int> b{0};
        for (int i = 1; i + k - 1 <= n; ++i)
        {
          auto [x, y] = minmax_element(a.begin() + i, a.begin() + i + k);
          b.push_back(low ? *x : *y);
        }
        CHECK(window_extreme(a, k, low) == b);
      }
  };
  sequence({});
  for (int n = 0, t = 1; n <= 7; ++n, t *= 3)
  {
    for (int mask = 0; mask < t; ++mask)
    {
      vector<int> a(n + 1, LLONG_MIN);
      for (int i = 1, x = mask; i <= n; ++i, x /= 3)
        a[i] = x % 3 == 0 ? LLONG_MIN : x % 3 == 1 ? 0 : LLONG_MAX;
      sequence(a);
    }
  }

  stress("statistics_sequence",
         [&](mt19937_64& rng)
         {
           int n = rnd(rng, 1, 45);
           record_case(n);
           vector<int> a(n + 1);
           for (int& x : a) x = rng() & 1 ? (int)rng() : rnd(rng, -2, 2);
           sequence(a);
         });
  stress("statistics_dominate_sum",
         [](mt19937_64& rng)
         {
           // 每个子数组只归给一个位置，贡献相加等于逐个子数组求最大值。
           int n = rnd(rng, 1, 30), sum = 0, want = 0;
           vector<int> a(n + 1);
           for (int& x : a) x = rnd(rng, -3, 3);
           auto range = dominate_range(a);
           for (int i = 1; i <= n; ++i)
           {
             auto [l, r] = range[i];
             sum += a[i] * (i - l + 1) * (r - i + 1);
             int mx = a[i];
             for (int j = i; j <= n; ++j) want += mx = max(mx, a[j]);
           }
           CHECK(sum == want);
         });
  stress("statistics_rectangles",
         [](mt19937_64& rng)
         {
           int n = rnd(rng, 1, 6), m = rnd(rng, 1, 6);
           record_case(n, m);
           vector a(n + 1, vector<int>(m + 1));
           for (auto& row : a)
             for (int& x : row) x = (int)rng();
           for (int h = 1; h <= n; ++h)
             for (int w = 1; w <= m; ++w)
               for (bool low : {true, false})
               {
                 vector b(n - h + 2, vector<int>(m - w + 2));
                 for (int i = 1; i + h <= n + 1; ++i)
                   for (int j = 1; j + w <= m + 1; ++j)
                   {
                     int ans = a[i][j];
                     for (int x = i; x < i + h; ++x)
                       for (int y = j; y < j + w; ++y)
                         ans = low ? min(ans, a[x][y]) : max(ans, a[x][y]);
                     b[i][j] = ans;
                   }
                 CHECK(window_extreme_2d(a, h, w, low) == b);
               }
         });
  stress("heap_cancellation",
         [](mt19937_64& rng)
         {
           vector<int> a;
           ErasableHeap h;
           for (int i = 0; i < 180; ++i)
           {
             int op = rnd(rng, 0, 9);
             if (a.empty() || op < 5)
             {
               int v = op == 0 ? -1000000000 : op == 1 ? 1000000000 : rnd(rng, -2, 2);
               h.push(v);
               a.push_back(v);
             }
             else if (op < 9)
             {
               auto it = a.begin() + rng() % a.size();
               h.erase(*it);
               a.erase(it);
             }
             else
             {
               auto it = max_element(a.begin(), a.end());
               CHECK(h.pop() == *it);
               a.erase(it);
             }
             CHECK(h.size() == ssize(a));
             if (i % 11 == 0)
             {
               if (a.empty()) CHECK(!h.top());
               else CHECK(h.top() == *max_element(a.begin(), a.end()));
             }
           }
           sort(a.begin(), a.end(), greater<>());
           for (int x : a) CHECK(h.pop() == x);
           CHECK(!h.top() && !h.pop() && !h.size());
         });
  // 固定为奇乘数 1，低位键即使扩桶也会挤在一起。
  HashTable chain(1, 0);
  for (int i = 1; i <= 128; ++i) chain[i] = i;
  for (int i = 1; i <= 128; ++i) CHECK(chain.get(i) == i);
  chain.clear();
  for (int i = 1; i <= 128; ++i) CHECK(!chain.contains(i));
  chain[ULLONG_MAX] = 0;
  CHECK(chain.contains(ULLONG_MAX) && !chain.get(ULLONG_MAX));
  stress("hash_reset",
         [](mt19937_64& rng)
         {
           int b = rnd(rng, 1, 32);
           u64 seed = rng();
           record_case(b, seed);
           HashTable t(b, seed);
           map<u64, int> ref;
           for (int step = 0; step < 6; ++step)
           {
             for (int i = 0; i < 50; ++i)
             {
               u64 k = i % 5 == 0   ? ULLONG_MAX
                       : i % 5 == 1 ? 0
                       : i % 5 == 2 ? rng()
                                    : b * (rng() % 32);
               CHECK(t.contains(k) == ref.contains(k));
               CHECK(t.get(k) == (ref.contains(k) ? ref.at(k) : 0));
               int v = (int)rng();
               t[k] = v;
               ref[k] = v;
             }
             for (auto [x, v] : ref) CHECK(t.contains(x) && t.get(x) == v);
             t.clear();
             for (auto [x, v] : ref) CHECK(!t.contains(x) && !t.get(x));
             ref.clear();
           }
         });
}
