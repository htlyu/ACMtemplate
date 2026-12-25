#include "tests/test.hpp"
#include "algo/data_structure/distinct_with_updates.hpp"
#include "algo/data_structure/distinct_with_updates_fast.hpp"
#include "algo/data_structure/equal_span.hpp"
#include "algo/data_structure/equal_span_fast.hpp"
#include "algo/data_structure/mo.hpp"
#include "algo/data_structure/mo_fast.hpp"
#include "algo/data_structure/mo_frequency.hpp"
#include "algo/data_structure/mo_frequency_fast.hpp"
#include "algo/data_structure/mo_order.hpp"
#include "algo/data_structure/mo_order_fast.hpp"
#include "algo/data_structure/mo_updates.hpp"
#include "algo/data_structure/mo_updates_fast.hpp"
#include "algo/data_structure/range_mode.hpp"
#include "algo/data_structure/range_mode_fast.hpp"
#include "algo/data_structure/ranks.hpp"
#include "algo/data_structure/rollback_mo.hpp"
#include "algo/data_structure/rollback_mo_fast.hpp"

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

// 统计量只看区间里的位置，并检查没有重复加入、也没有删掉不存在的位置。
vector<int> run_mo(auto run, int n, const Queries& q)
{
  vector<char> in(n + 1);
  int sum = 0;
  auto add = [&](int i)
  {
    CHECK(!in[i]);
    in[i] = 1, sum += i * i;
  };
  auto del = [&](int i)
  {
    CHECK(in[i]);
    in[i] = 0, sum -= i * i;
  };
  return run(n, q, add, del, [&](int i) { return sum * 1000 + i; });
}
vector<int> run_rollback(auto run, int n, const Queries& q)
{
  vector<int> st;
  auto add = [&](int i, int cur)
  {
    st.push_back(i);
    return cur + i * i;
  };
  auto undo = [&](int i)
  {
    CHECK(!st.empty() && st.back() == i);
    st.pop_back();
  };
  auto ans = run(n, q, 0LL, add, undo);
  CHECK(st.empty());
  return ans;
}
vector<int> run_updates(auto run, const vector<int>& a, const vector<array<int, 3>>& ops)
{
  // 相等的数对个数，任何时候都不能删出负的个数。
  map<int, int> cnt;
  int s = 0;
  auto add = [&](int v) { s += cnt[v]++; };
  auto del = [&](int v)
  {
    s -= --cnt[v];
    CHECK(cnt[v] >= 0);
  };
  return run(a, ops, add, del, [&] { return s; });
}

void test()
{
  auto mo_old = [](auto&&... x) { return mo(x...); };
  auto mo_new = [](auto&&... x) { return fast::mo(x...); };
  auto roll_old = [](auto&&... x) { return rollback_mo(x...); };
  auto roll_new = [](auto&&... x) { return fast::rollback_mo(x...); };
  auto upd_old = [](auto&&... x) { return mo_updates(x...); };
  auto upd_new = [](auto&&... x) { return fast::mo_updates(x...); };

  // 空数组、没有询问。
  CHECK(run_mo(mo_new, 0, {}).empty() && run_mo(mo_new, 9, {}).empty());
  CHECK(run_rollback(roll_new, 0, {}).empty() && run_rollback(roll_new, 9, {}).empty());
  CHECK(run_updates(upd_new, {0}, {}).empty());
  CHECK(run_updates(upd_new, {0, 1}, {{'R', 1, 5}}).empty());
  CHECK(fast::distinct_with_updates({0}, {}).empty());
  CHECK(fast::equal_span({0}, {}).empty() && fast::equal_span({0, 3}, {}).empty());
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
             // 普通莫队的优化版只按宽为 w 的桶排，同桶内次序不限。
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
  stress("fast_mo",
         [&](auto& rng)
         {
           int n = rnd(rng, 0, 100);
           auto q = ranges_of(rng, n, rnd(rng, 0, rnd(rng, 0, 1) ? 5 : 100));
           auto a = values(rng, n);
           record_case(a, q);
           CHECK(run_mo(mo_new, n, q) == run_mo(mo_old, n, q));
           CHECK(run_rollback(roll_new, n, q) == run_rollback(roll_old, n, q));
           CHECK(fast::equal_span(a, q) == equal_span(a, q));
         });
  stress("fast_mo_updates",
         [&](auto& rng)
         {
           int n = rnd(rng, 1, 60), m = rnd(rng, 0, 100), p = rnd(rng, 0, 4);
           auto a = values(rng, n), v = values(rng, m);
           vector<array<int, 3>> ops;
           for (int i = 1; i <= m; ++i)
           {
             int l = rnd(rng, 1, n), r = rnd(rng, l, n);
             if (rnd(rng, 0, 3) < p) ops.push_back({'Q', l, r});
             // 修改用什么字母都行。
             else ops.push_back({"RCM"[i % 3], l, rnd(rng, 0, 1) ? v[i] : a[r]});
           }
           record_case(a, ops);
           CHECK(run_updates(upd_new, a, ops) == run_updates(upd_old, a, ops));
           CHECK(fast::distinct_with_updates(a, ops) == distinct_with_updates(a, ops));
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
        vector<array<int, 3>> ops;
        for (auto& [l, r] : q)
        {
          l = rnd(rng, 1, n), r = rnd(rng, l, n);
          ops.push_back({'Q', l, r});
          ops.push_back({'R', rnd(rng, 1, n), rnd(rng, -k, k)});
        }
        CHECK(run_mo(mo_new, n, q) == run_mo(mo_old, n, q));
        CHECK(run_rollback(roll_new, n, q) == run_rollback(roll_old, n, q));
        CHECK(fast::equal_span(a, q) == equal_span(a, q));
        CHECK(fast::distinct_with_updates(a, ops) == distinct_with_updates(a, ops));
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
        vector<array<int, 3>> ops;
        vector<int> times, kinds, span;
        fast::RangeMode mode(a);
        for (int l = 1; l <= n; ++l)
          for (int r = l; r <= n; ++r)
          {
            q.emplace_back(l, r);
            ops.push_back({'Q', l, r});
            map<int, int> cnt, first;
            int far = 0, best = 0, who = 0;
            for (int i = l; i <= r; ++i)
            {
              ++cnt[a[i]];
              far = max(far, i - first.try_emplace(a[i], i).first->second);
            }
            for (auto [x, c] : cnt)
              if (c > best) best = c, who = x;
            CHECK(mode.query(l, r) == who);
            times.push_back(best);
            kinds.push_back(cnt.size());
            span.push_back(far);
          }
        CHECK(fast::mode_frequency(a, q) == times);
        CHECK(fast::equal_span(a, q) == span);
        CHECK(fast::distinct_with_updates(a, ops) == kinds);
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
           CHECK(fast::equal_span(a, q) == equal_span(a, q));
           RangeMode x(a);
           fast::RangeMode y(a);
           for (auto [l, r] : q) CHECK(x.query(l, r) == y.query(l, r));
           // 答案不是整数：最多的次数，以及达到它的最小值。
           auto solve = [&](auto run)
           {
             map<int, int> cnt;
             auto add = [&](int i, pair<int, int> cur)
             { return max(cur, pair{++cnt[a[i]], -a[i]}); };
             return run(n, q, pair<int, int>{}, add, [&](int i) { --cnt[a[i]]; });
           };
           auto ans = solve(roll_new);
           for (int i = 0; i < ssize(q); ++i)
             CHECK(-ans[i].second == x.query(q[i].first, q[i].second));
           CHECK(ans == solve(roll_old));
         });
}
