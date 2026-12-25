#include "tests/test.hpp"
#include "algo/data_structure/mo_frequency.hpp"
#include "algo/data_structure/mo_order.hpp"
#include "algo/data_structure/range_mode.hpp"
#include "algo/data_structure/ranks.hpp"
#include "algo/data_structure/rollback_mo.hpp"

// 两份同名，优化版放进命名空间才能互相对拍。正常版要先包含。
namespace fast
{
#include "algo/data_structure/mo_frequency_fast.hpp"
#include "algo/data_structure/mo_order_fast.hpp"
#include "algo/data_structure/range_mode_fast.hpp"
} // namespace fast

using Queries = vector<pair<int, int>>;

// 下标 0 占位。值的种类从全相同到全不同，跨度从连续到 ±10⁹。
vector<int> values(mt19937_64& rng, int n)
{
  int k = array<int, 6>{1, 2, 5, n + 1, n + 2, 1000000000}[rnd(rng, 0, 5)];
  int base = array<int, 4>{0, -k / 2, -1000000000, 1000000000 - k}[rnd(rng, 0, 3)];
  // 间隔放大后，不同值很少，跨度却很大，会走排序那一支。
  int step = k < 1000 && rnd(rng, 0, 1) ? 1000000 : 1;
  vector<int> a(n + 1);
  for (int i = 1; i <= n; ++i) a[i] = base + step * rnd(rng, 0, k);
  if (n > 1 && rnd(rng, 0, 3) == 0) a[1] = -1000000000, a[n] = 1000000000;
  return a;
}
Queries ranges_of(mt19937_64& rng, int n, int m)
{
  Queries q(n ? m : 0);
  int kind = rnd(rng, 0, 3);
  for (auto& [l, r] : q)
  {
    l = rnd(rng, 1, n);
    r = rnd(rng, l, n);
    // 很短的区间、全都一样的区间。
    if (kind == 1) r = min(n, l + rnd(rng, 0, 3));
    if (kind == 2) l = 1, r = n;
  }
  return q;
}

void test()
{
  CHECK(fast::mode_frequency({}, {}).empty() && fast::mode_frequency({0}, {}).empty());

  stress("fast_mo_order",
         [&](auto& rng)
         {
           int n = rnd(rng, 0, 150), m = n ? rnd(rng, 0, 200) : 0;
           auto q = ranges_of(rng, n, m);
           record_case(n, m, q);
           for (bool roll : {false, true})
           {
             auto key = [&](int i) { return q[i]; };
             auto [b, head, next] = mo_order(n, m, key, roll);
             auto [c, first, after] = fast::mo_order(n, m, key, roll);
             CHECK(b == c && head.size() == first.size() && after.size() == next.size());
             // 不要求 roll 时，优化版只按宽为 w 的桶排，同桶内次序不限。
             int w = roll ? 1 : (int)bit_floor(u64(n / (m + 1))) * 2;
             w = max<int>(w, 1);
             vector<char> done(m);
             for (int k = 0; k < ssize(head); ++k)
             {
               vector<int> x, y;
               for (int i = head[k]; i >= 0; i = next[i]) x.push_back(q[i].second);
               for (int i = first[k]; i >= 0; i = after[i])
               {
                 CHECK(!done[i] && q[i].first / b == k);
                 done[i] = 1;
                 y.push_back(q[i].second);
               }
               if (roll) CHECK(x == y);
               for (int j = 1; j < ssize(y); ++j)
                 CHECK(!roll && k % 2 ? y[j] < y[j - 1] + w : y[j] > y[j - 1] - w);
               ranges::sort(x);
               ranges::sort(y);
               CHECK(x == y);
             }
           }
         });
  stress("fast_mode",
         [&](auto& rng)
         {
           // 高低频的分界是 4√m，所以询问数从 1 到上百都要有。
           int n = rnd(rng, 1, rnd(rng, 0, 3) ? 60 : 300);
           auto a = values(rng, n);
           auto q = ranges_of(rng, n, rnd(rng, 1, array{2, 20, 150}[rnd(rng, 0, 2)]));
           record_case(a, q);
           CHECK(fast::mode_frequency(a, q) == mode_frequency(a, q));
           RangeMode x(a);
           fast::RangeMode y(a);
           for (auto [l, r] : q) CHECK(x.query(l, r) == y.query(l, r));
         });
  // 一种值恰好出现 4√m 次或多一次，正好在高低频分界的两侧。
  for (int m : {1, 4, 16, 25})
    for (int extra : {-1, 0, 1})
      for (int gap : {1, 1000000000})
      {
        int c = 4 * sqrt(m) + extra;
        vector<int> a(1);
        for (int i = 0; i < c; ++i)
        {
          a.push_back(gap);
          if (i % 2) a.push_back(-gap);
        }
        Queries q;
        for (int i = 0; i < m; ++i) q.emplace_back(1 + i % 3, ssize(a) - 1 - i % 2);
        CHECK(fast::mode_frequency(a, q) == mode_frequency(a, q));
      }
  // 规模大一些，块数和跳跃步数都更多。
  {
    mt19937_64 rng(5);
    for (int n : {1023, 1024, 3000})
      for (int k : {1, 3, 40, 1000000000})
      {
        vector<int> a(n + 1);
        for (int i = 1; i <= n; ++i) a[i] = rnd(rng, -k, k);
        Queries q(1000);
        for (auto& [l, r] : q) l = rnd(rng, 1, n), r = rnd(rng, l, n);
        CHECK(fast::mode_frequency(a, q) == mode_frequency(a, q));
        RangeMode x(a);
        fast::RangeMode y(a);
        for (auto [l, r] : q) CHECK(x.query(l, r) == y.query(l, r));
      }
  }
  // 小数组全枚举，与逐个数的暴力比。占位的 a[0] 故意填和数组里一样的值。
  for (int n = 1; n <= 5; ++n)
    for (int code = 0; code < pow(3, n); ++code)
      for (int gap : {1LL, 1000000000000000000LL})
      {
        vector<int> a(n + 1, gap);
        for (int i = 1, x = code; i <= n; ++i, x /= 3) a[i] = (x % 3 - 1) * gap;
        Queries q;
        vector<int> times;
        fast::RangeMode mode(a);
        for (int l = 1; l <= n; ++l)
          for (int r = l; r <= n; ++r)
          {
            q.emplace_back(l, r);
            map<int, int> cnt;
            int best = 0, who = 0;
            for (int i = l; i <= r; ++i) ++cnt[a[i]];
            for (auto [x, c] : cnt)
              if (c > best) best = c, who = x;
            CHECK(mode.query(l, r) == who);
            times.push_back(best);
          }
        CHECK(fast::mode_frequency(a, q) == times);
      }
  // 最大值减最小值恰在 n 的两侧，正好换离散化的办法。
  for (int n : {2, 3, 30, 200})
    for (int d : {n - 1, n, n + 1})
      for (int low : {-1000000000, -1, 0, 7})
      {
        vector<int> a(n + 1, low + d / 2);
        a[n] = low, a[1] = low + d;
        Queries q;
        for (int l = 1; l <= n; l += 1 + n / 20)
          for (int r = l; r <= n; r += 1 + n / 20) q.emplace_back(l, r);
        CHECK(fast::mode_frequency(a, q) == mode_frequency(a, q));
      }
  stress("fast_mo_order_zero",
         [&](auto& rng)
         {
           // 直接调用时端点可以取 0 和 n，左端也可以比右端大。
           int n = rnd(rng, 0, 40), m = rnd(rng, 0, 60);
           Queries q(m);
           for (auto& [x, y] : q) x = rnd(rng, 0, n), y = rnd(rng, 0, n);
           record_case(n, q);
           for (bool roll : {false, true})
           {
             auto [b, head, next] =
                 fast::mo_order(n, m, [&](int i) { return q[i]; }, roll);
             int seen = 0;
             for (int k = 0; k < ssize(head); ++k)
               for (int i = head[k], last = 0; i >= 0; i = next[i], ++seen)
               {
                 CHECK(q[i].first / b == k && (!roll || last <= q[i].second));
                 last = q[i].second;
               }
             CHECK(seen == m);
           }
         });
  stress("fast_mode_runs",
         [&](auto& rng)
         {
           // 一段段相同的数，个别值特别多：高频和低频同时出现，
           // 低频值也能出现几十次，补成整块后的众数时对时错。
           int n = rnd(rng, 1, 250), k = rnd(rng, 1, 12), run = rnd(rng, 1, 40);
           vector<int> a(1, rnd(rng, -9, 9));
           while (ssize(a) <= n)
           {
             int x = min(rnd(rng, 0, k), rnd(rng, 0, k)) * 1000 - 3000;
             for (int c = rnd(rng, 1, run); c && ssize(a) <= n; --c) a.push_back(x);
           }
           auto q = ranges_of(rng, n, rnd(rng, 1, array{3, 30, 150}[rnd(rng, 0, 2)]));
           // 很多询问共用一个右端点。
           if (rnd(rng, 0, 2) == 0)
             for (auto& [l, r] : q) r = n;
           record_case(a, q);
           CHECK(fast::mode_frequency(a, q) == mode_frequency(a, q));
           RangeMode x(a);
           fast::RangeMode y(a);
           for (auto [l, r] : q) CHECK(x.query(l, r) == y.query(l, r));
           // 答案不是整数：最多的次数，以及达到它的最小值。
           map<int, int> cnt;
           auto add = [&](int i, pair<int, int> cur)
           { return max(cur, pair{++cnt[a[i]], -a[i]}); };
           auto ans =
               rollback_mo(n, q, pair<int, int>{}, add, [&](int i) { --cnt[a[i]]; });
           for (int i = 0; i < ssize(q); ++i)
             CHECK(-ans[i].second == x.query(q[i].first, q[i].second));
         });
}
