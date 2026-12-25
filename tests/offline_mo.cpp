#include "tests/test.hpp"
#include "algo/data_structure/mo.hpp"
#include "algo/data_structure/ranks.hpp"
#include "algo/data_structure/range_blocks.hpp"
#include "algo/data_structure/range_mode.hpp"
#include "algo/data_structure/mo_frequency.hpp"
#include "algo/data_structure/mo_updates.hpp"
#include "algo/data_structure/rollback_mo.hpp"
#include "algo/data_structure/tree_mo.hpp"
#include "algo/data_structure/mo_order.hpp"
#include "algo/data_structure/distinct_with_updates.hpp"
#include "algo/data_structure/equal_span.hpp"
#include "algo/data_structure/max_frequency_product.hpp"
#include "algo/data_structure/path_distinct.hpp"
#include "algo/data_structure/rectangle_sum.hpp"

void test()
{
  // 坐标很大、所有询问相同，且 key 可以返回引用对。
  {
    auto single =
        mo_order(1000000000, 1, [](int) { return pair<int32_t, int32_t>{1, 1}; });
    CHECK(get<1>(single)[0] == 0 && get<2>(single)[0] == -1);
    constexpr int n = 900000000;
    auto key = [](int) { return pair<int32_t, int32_t>{400000000, 400000000}; };
    auto [b, head, next] = mo_order(n, 8, key);
    CHECK(b == 300000001 && head.size() == 3);
    int seen = 0;
    for (int i = head[1]; i >= 0; i = next[i]) seen |= 1LL << i;
    CHECK(seen == 255);
    int x = 400000000, y = x;
    auto same = mo_order(n, 8, [&](int) { return pair<int&, int&>{x, y}; });
    CHECK(x == y && same == tuple(b, head, next));
    auto small = mo_order(n, 8, [&](int) { return pair<const int&, const int&>{x, y}; });
    CHECK(small == same);
  }
  // 相邻两问没有公共部分，区间要从一头走到另一头。
  {
    constexpr int h = (1 << 20) - 1;
    vector<pair<int, int>> q{{h, h}, {h - 1, h - 1}, {1, 1}, {h - 3, h}, {h, h}};
    int val = 0;
    auto toggle = [&](int pos) { val ^= pos; };
    CHECK(mo(h, {{h, h}, {h - 1, h - 1}}, toggle, toggle, [&](int) { return val; }) ==
          vector<int>({h, h - 1}));
    val = 0;
    auto ans = mo(h, q, toggle, toggle, [&](int) { return val; });
    CHECK(ans == vector<int>({h, h - 1, 1, 0, h}));
    CHECK(mo(h, {}, toggle, toggle, [&](int) { return val; }).empty());
  }
  {
    int n = 95000;
    vector<int> a(n + 1, LLONG_MIN);
    vector<pair<int, int>> q{{1, n}, {n, n}, {2, n - 1}};
    CHECK(mode_frequency(a, q) == vector<int>({n, 1, n - 2}));
    for (int i = 1; i <= n; ++i) a[i] += i % 128;
    CHECK(mode_frequency(a, q) == vector<int>({(n + 127) / 128, 1, (n - 2 + 127) / 128}));
    for (int i = 1; i <= n; ++i)
      a[i] = i == 1 ? LLONG_MIN : i == n ? LLONG_MAX : i % 2048;
    CHECK(mode_frequency(move(a), q) ==
          vector<int>({(n - 2 + 2047) / 2048, 1, (n - 2 + 2047) / 2048}));
  }
  CHECK(mode_frequency({LLONG_MIN, 0, 1, 0, 0}, {{1, 4}, {1, 1}, {2, 2}}) ==
        vector<int>({3, 1, 1}));
  CHECK(distinct_with_updates({0, 0, LLONG_MAX}, {{'R', 1, LLONG_MAX},
                                                  {'Q', 1, 2},
                                                  {'R', 2, LLONG_MIN},
                                                  {'Q', 2, 2},
                                                  {'Q', 1, 2}}) ==
        vector<int>({1, 1, 2}));
  // 除了 Q，别的字母都是修改。漏收新值会让编号越界。
  CHECK(distinct_with_updates({0, 1, 1},
                              {{'C', 1, 9}, {'Q', 1, 2}, {'M', 2, 9}, {'Q', 1, 2}}) ==
        vector<int>({2, 1}));
  stress("mo_order",
         [](mt19937_64& rng)
         {
           int n = rnd(rng, 1, 128), m = rnd(rng, 0, 150);
           vector<pair<int, int>> q;
           vector<int> sum;
           while (ssize(q) < m)
           {
             int l = rnd(rng, 1, n), r = rnd(rng, l, n);
             q.emplace_back(l, r);
             sum.push_back((l + r) * (r - l + 1) / 2);
           }
           auto [b, head, next] = mo_order(n, m, [&](int i) { return q[i]; }, true);
           vector<char> done(m);
           for (int j = 0; j < ssize(head); ++j)
           {
             int last = 0;
             for (int i = head[j]; i != -1; i = next[i])
             {
               CHECK(!done[i] && q[i].first / b == j && q[i].second >= last);
               last = q[i].second;
               done[i] = 1;
             }
           }
           CHECK(count(done.begin(), done.end(), 1) == m);
           vector<char> seen(n + 1);
           int total = 0;
           CHECK(mo(
                     n, q,
                     [&](int i)
                     {
                       CHECK(!seen[i]);
                       seen[i] = 1;
                       total += i;
                     },
                     [&](int i)
                     {
                       CHECK(seen[i]);
                       seen[i] = 0;
                       total -= i;
                     },
                     [&](int i)
                     {
                       CHECK(total == sum[i]);
                       return total;
                     }) == sum);
           vector<int> history;
           CHECK(rollback_mo(
                     n, q, 0LL,
                     [&](int i, int cur)
                     {
                       history.push_back(i);
                       return cur + i;
                     },
                     [&](int i)
                     {
                       CHECK(!history.empty() && history.back() == i);
                       history.pop_back();
                     }) == sum);
           CHECK(history.empty());
         });
  RangeBlocks tagged({0, 1000000000, 0, 0, 0});
  tagged.add(1, 2, -10);
  tagged.add(1, 1, 1);
  CHECK(tagged.count_less(1, 1, 0) == 0);
  CHECK(mode_frequency({0}, {}).empty());
  {
    // 同一右端点挂很多询问，答案从小到大都有。次数恰等于 4√m 仍算低频值。
    vector<int> a(66, LLONG_MIN);
    a[65] = LLONG_MAX;
    vector<pair<int, int>> q;
    vector<int> ans;
    for (int i = 1; i <= 64; ++i)
      for (int j = 0; j < 4; ++j)
      {
        q.emplace_back(i, 65);
        ans.push_back(65 - i);
      }
    CHECK(mode_frequency(a, q) == ans);
    a[65] = a[1];
    for (auto& x : ans) ++x;
    CHECK(mode_frequency(a, q) == ans);
  }
  CHECK(mode_frequency({}, {}).empty());
  CHECK(mode_frequency({0, 1, 1, 2, 2, 1}, {{1, 5}, {4, 5}, {2, 5}, {5, 5}, {1, 5}}) ==
        vector<int>({3, 1, 2, 1, 3}));
  // 一种值恰过阈值，另两种在阈值及以下，端点乱序且交错复用。
  {
    vector<int> a(1);
    for (int i = 0; i < 17; ++i)
    {
      if (i < 15) a.push_back(LLONG_MIN);
      a.push_back(LLONG_MAX);
      if (i < 16) a.push_back(0);
    }
    vector<pair<int, int>> q;
    vector<int> res;
    for (int i = 0; i < 16; ++i)
    {
      int l = 1 + i * 19 % 22, r = 48 - i % 4;
      q.emplace_back(l, r);
      map<int, int> cnt;
      int best = 0;
      for (int j = l; j <= r; ++j) best = max(best, ++cnt[a[j]]);
      res.push_back(best);
    }
    CHECK(mode_frequency(a, q) == res);
  }
  CHECK(distinct_with_updates({0}, {}).empty());
  CHECK(equal_span({0}, {}).empty());
  CHECK(max_frequency_product({0, 1000000000, 1000000000}, {{1, 2}})[0] == 2000000000);
  RangeBlocks extreme({0, -1000000000, 0, 1000000000});
  extreme.add(1, 1, 5);
  CHECK(extreme.count_less(1, 3, -1000000000) == 0);
  CHECK(extreme.count_less(1, 3, 1000000000) == 2);

  stress("range_blocks",
         [](mt19937_64& rng)
         {
           int n = rnd(rng, 1, 90);
           vector<int> a(n + 1);
           for (int i = 1; i <= n; ++i) a[i] = rnd(rng, -20, 20);
           RangeBlocks blocks(a);
           for (int step = 0; step < 120; ++step)
           {
             int l = rnd(rng, 1, n), r = rnd(rng, l, n), x = rnd(rng, -20, 20);
             if (rng() & 1)
             {
               blocks.add(l, r, x);
               for (int i = l; i <= r; ++i) a[i] += x;
             }
             else
             {
               int cnt = 0;
               for (int i = l; i <= r; ++i) cnt += a[i] < x;
               CHECK(blocks.count_less(l, r, x) == cnt);
             }
           }
         });

  stress("mode_and_rollback_mo",
         [](mt19937_64& rng)
         {
           int n = rnd(rng, 1, 60);
           vector<int> a(n + 1), positive(n + 1);
           for (int i = 1; i <= n; ++i)
           {
             a[i] = rnd(rng, -6, 6);
             positive[i] = abs(a[i]);
           }
           RangeMode mode(a);
           vector<pair<int, int>> q;
           vector<int> freq, span;
           vector<int> product;
           for (int rep = 0; rep < 80; ++rep)
           {
             int l = rnd(rng, 1, n), r = rnd(rng, l, n);
             q.emplace_back(l, r);
             map<int, int> count, weighted, first;
             int width = 0, score = 0;
             for (int i = l; i <= r; ++i)
             {
               int x = a[i];
               ++count[x];
               if (!first.count(x)) first[x] = i;
               width = max(width, i - first[x]);
               score = max(score, ++weighted[abs(x)] * abs(x));
             }
             auto [value, times] =
                 *ranges::max_element(count, {}, [](auto p) { return p.second; });
             CHECK(mode.query(l, r) == value);
             freq.push_back(times);
             span.push_back(width);
             product.push_back(score);
           }
           CHECK(mode_frequency(a, q) == freq);
           CHECK(equal_span(a, q) == span);
           CHECK(max_frequency_product(positive, q) == product);
         });

  stress("range_distinct",
         [](mt19937_64& rng)
         {
           // 区间里有几种数：说明里莫队和矩形求和两种写法，都与暴力对拍。
           int n = rnd(rng, 1, 40), v = rnd(rng, 1, 12), m = rnd(rng, 0, 40);
           vector<int> a(n + 1), last(v + 1), cnt(v + 1), want;
           vector<array<int, 3>> points;
           for (int i = 1; i <= n; ++i)
           {
             a[i] = rnd(rng, 1, v);
             points.push_back({last[a[i]], i, 1});
             last[a[i]] = i;
           }
           vector<pair<int, int>> q;
           vector<array<int, 4>> rect;
           while (m--)
           {
             int l = rnd(rng, 1, n), r = rnd(rng, l, n);
             q.emplace_back(l, r);
             rect.push_back({0, l, l - 1, r});
             want.push_back(set<int>(a.begin() + l, a.begin() + r + 1).size());
           }
           record_case(a, q);
           CHECK(rectangle_sum(points, rect) == want);
           int s = 0;
           CHECK(mo(
                     n, q, [&](int i) { s += !cnt[a[i]]++; },
                     [&](int i) { s -= !--cnt[a[i]]; }, [&](int) { return s; }) == want);
         });

  stress("mo_updates",
         [](mt19937_64& rng)
         {
           int n = rnd(rng, 1, 60), m = rnd(rng, 1, 100);
           vector<int> a(n + 1);
           for (int i = 1; i <= n; ++i) a[i] = rnd(rng, -8, 8);
           auto initial = a;
           vector<int> expected;
           vector<array<int, 3>> ops;
           while (m--)
           {
             int l = rnd(rng, 1, n);
             if (rng() % 2)
             {
               int r = rnd(rng, l, n);
               ops.push_back({'Q', l, r});
               expected.push_back(set<int>(a.begin() + l, a.begin() + r + 1).size());
             }
             else
             {
               a[l] = rnd(rng, -10, 10);
               ops.push_back({'R', l, a[l]});
             }
           }
           CHECK(distinct_with_updates(initial, ops) == expected);
         });

  stress("tree_mo",
         [](mt19937_64& rng)
         {
           int n = rnd(rng, 1, 70);
           vector<vector<int>> g(n + 1);
           vector<int> c(n + 1);
           for (int i = 1; i <= n; ++i)
           {
             c[i] = rnd(rng, -6, 7);
             if (i > 1)
             {
               int p = rnd(rng, 1, i - 1);
               g[i].push_back(p);
               g[p].push_back(i);
             }
           }
           vector<pair<int, int>> q;
           vector<int> expected;
           for (int step = 0; step < 50; ++step)
           {
             int u = rnd(rng, 1, n), v = rnd(rng, 1, n);
             q.emplace_back(u, v);
             vector<int> pre(n + 1, -1), order{u};
             pre[u] = 0;
             for (int i = 0; i < ssize(order); ++i)
             {
               int x = order[i];
               for (int y : g[x])
                 if (pre[y] == -1)
                 {
                   pre[y] = x;
                   order.push_back(y);
                 }
             }
             set<int> colors;
             for (int x = v; x; x = pre[x]) colors.insert(c[x]);
             expected.push_back(colors.size());
           }
           CHECK(path_distinct(Hld(g, rnd(rng, 1, n)), c, q) == expected);
         });
}
