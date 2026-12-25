#include "tests/test.hpp"
#include "algo/data_structure/frequency_forest.hpp"
#include "algo/data_structure/li_chao.hpp"
#include "algo/data_structure/next_greater.hpp"
#include "algo/data_structure/offline_connectivity.hpp"
#include "algo/data_structure/range_knapsack.hpp"
#include "algo/data_structure/rollback_dsu.hpp"
#include "algo/data_structure/sliding_window.hpp"
#include "algo/data_structure/sliding_window_2d.hpp"
#include "algo/data_structure/sparse_table.hpp"
#include "algo/data_structure/sparse_table_2d.hpp"

// 两份同名，优化版放进命名空间才能互相对拍。正常版要先包含。
namespace fast
{
#include "algo/data_structure/frequency_forest_fast.hpp"
#include "algo/data_structure/li_chao_fast.hpp"
#include "algo/data_structure/next_greater_fast.hpp"
#include "algo/data_structure/offline_connectivity_fast.hpp"
#include "algo/data_structure/range_knapsack_fast.hpp"
#include "algo/data_structure/rollback_dsu_fast.hpp"
#include "algo/data_structure/sliding_window_2d_fast.hpp"
#include "algo/data_structure/sliding_window_fast.hpp"
#include "algo/data_structure/sparse_table_2d_fast.hpp"
#include "algo/data_structure/sparse_table_fast.hpp"
} // namespace fast

// 滑窗求最小还是最大必须写明，不写 minimum 应当编译不过。
template <class T>
concept OmitMinimum = requires(T a, vector<T> b) { window_extreme(a, 1); } ||
                      requires(T a, vector<T> b) { window_extreme_2d(b, 1, 1); } ||
                      requires(T a, vector<T> b) { fast::window_extreme(a, 1); } ||
                      requires(T a, vector<T> b) { fast::window_extreme_2d(b, 1, 1); };
static_assert(!OmitMinimum<vector<int>>);

// 长为 n+1 的数组，第 0 项占位。值域有时很小，重复值就多。
vector<int> values(mt19937_64& rng, int n)
{
  int k = array{0, 1, 5, 1000000000}[rnd(rng, 0, 3)], kind = rnd(rng, 0, 3);
  vector<int> a(n + 1);
  for (int i = 1; i <= n; ++i) a[i] = rnd(rng, -k, k);
  if (kind == 0) sort(a.begin() + 1, a.end());
  if (kind == 1) sort(a.begin() + 1, a.end(), greater<>());
  return a;
}
vector<vector<int>> grid(mt19937_64& rng, int n, int m)
{
  vector<vector<int>> a(n + 1);
  for (int i = 1; i <= n; ++i) a[i] = values(rng, m);
  return a;
}

// 两边的袋放在同样的位置，a[i] 和 b[i] 应当装着一样的数。
template <bool Persistent> void forest(mt19937_64& rng)
{
  int n = array{1, 2, 7, 64, 1000, 1000000000}[rnd(rng, 0, 5)], few = rnd(rng, 0, 1);
  bool with_sum = rnd(rng, 0, 3);
  FrequencyForest<Persistent> f(n, with_sum);
  fast::FrequencyForest<Persistent> g(n, with_sum);
  vector<int> a(4), b(4);
  vector<map<int, int>> want(4);
  // 键有时只取靠近两端的几种。
  auto key = [&]
  {
    if (!few) return rnd(rng, 1, n);
    int x = min(n, rnd(rng, 1, 4));
    return rnd(rng, 0, 1) ? x : n + 1 - x;
  };
  auto same = [&](int i)
  {
    map<int, int> x, y;
    f.for_each(a[i], [&](int k, int c) { x[k] += c; });
    int last = 0;
    g.for_each(b[i],
               [&](int k, int c)
               {
                 CHECK(last < k && c > 0);
                 y[last = k] = c;
               });
    CHECK(x == want[i] && y == want[i]);
    CHECK(f.total(a[i]) == g.total(b[i]));
    if (with_sum) CHECK(f.mode(a[i]) == g.mode(b[i]));
    CHECK(f.mode_key(a[i]) == g.mode_key(b[i]));
    CHECK(f.mode_key(a[i], false) == g.mode_key(b[i], false));
    int l = key(), r = key();
    if (l > r) swap(l, r);
    CHECK(f.query(a[i], l, r) == g.query(b[i], l, r));
  };
  for (int q = 0; q < 25; ++q)
  {
    int op = rnd(rng, 0, 4), i = rnd(rng, 0, ssize(a) - 1), j = rnd(rng, 0, ssize(a) - 1);
    record_case(n, op, i, j);
    // 保留旧树时，结果写到新位置，旧位置最后还要再查一遍。
    int to = i;
    if (Persistent)
    {
      to = a.size();
      a.push_back(a[i]), b.push_back(b[i]), want.push_back(want[i]);
    }
    if (op <= 1)
    {
      int x = key(), d = rnd(rng, 0, 3);
      a[to] = f.add(a[i], x, d), b[to] = g.add(b[i], x, d);
      if (d) want[to][x] += d;
    }
    else if (op == 2 && !want[i].empty())
    {
      auto it = next(want[i].begin(), rnd(rng, 0, ssize(want[i]) - 1));
      auto [x, c] = *it;
      int d = rnd(rng, 0, 1) ? c : rnd(rng, 1, c);
      a[to] = f.add(a[i], x, -d), b[to] = g.add(b[i], x, -d);
      if (!(want[to][x] -= d)) want[to].erase(x);
    }
    else if (op == 3 && (Persistent || i != j))
    {
      a[to] = f.merge(a[i], a[j]), b[to] = g.merge(b[i], b[j]);
      auto other = want[j];
      for (auto [x, c] : other) want[to][x] += c;
      if (!Persistent) a[j] = b[j] = 0, want[j].clear();
    }
    else if (op == 4)
    {
      int l = key(), r = key();
      if (l > r) swap(l, r);
      auto [a1, a2] = f.split(a[i], l, r);
      auto [b1, b2] = g.split(b[i], l, r);
      a[to] = a1, b[to] = b1;
      map<int, int> out;
      for (auto [x, c] : want[i])
        if (l <= x && x <= r) out[x] = c;
      for (auto [x, c] : out) want[to].erase(x);
      a.push_back(a2), b.push_back(b2), want.push_back(out);
      same(ssize(a) - 1);
    }
    same(to);
  }
  for (int i = 0; i < ssize(a); ++i) same(i);
}

struct IntLine
{
  int k, b;
  int operator()(int x) const { return k * x + b; }
};

// 比较两棵李超树返回的编号，并列时也应当相同。
void envelope(mt19937_64& rng, auto& a, auto& b, int lo, int hi, int k, bool part)
{
  using T = decay_t<decltype(a.f[0].k)>;
  for (int q = 0; q < 40; ++q)
  {
    if (rnd(rng, 0, 1))
    {
      T s = rnd(rng, -k, k), t = rnd(rng, -k, k);
      int l = lo, r = hi;
      if (part && rnd(rng, 0, 2))
      {
        l = rnd(rng, lo, hi), r = rnd(rng, lo, hi);
        if (l > r) swap(l, r);
        if (!rnd(rng, 0, 3)) l = r;
      }
      record_case(s, t, l, r);
      if (part) CHECK(a.add({s, t}, l, r) == b.add({s, t}, l, r));
      else CHECK(a.add({s, t}) == b.add({s, t}));
    }
    int x = rnd(rng, 0, 3) ? rnd(rng, lo, hi) : rnd(rng, 0, 1) ? lo : hi;
    int i = a.query(x), j = b.query(x);
    record_case(x, i, j);
    CHECK(i == j);
    if (i) CHECK(a.value(i, x) == b.value(j, x));
  }
}

// 大一些的用例：节点反复回收再用，键集中在 2 的幂附近，树最深。
template <bool Persistent> void big_forest(mt19937_64& rng)
{
  int n = INT32_MAX, m = rnd(rng, 0, 300);
  FrequencyForest<Persistent> f(n);
  fast::FrequencyForest<Persistent> g(n);
  vector<int> a(m + 1), b(m + 1);
  auto key = [&]
  {
    int x = (1LL << rnd(rng, 0, 30)) + rnd(rng, -2, 2);
    return clamp(rnd(rng, 0, 1) ? x : n + 1 - x, 1LL, n);
  };
  auto same = [&](int p, int q)
  {
    vector<pair<int, int>> x, y;
    f.for_each(p, [&](int k, int c) { x.push_back({k, c}); });
    g.for_each(q, [&](int k, int c) { y.push_back({k, c}); });
    CHECK(x == y && f.total(p) == g.total(q) && f.mode(p) == g.mode(q));
    CHECK(f.mode_key(p) == g.mode_key(q) && f.mode_key(p, false) == g.mode_key(q, false));
    int l = key(), r = key();
    if (l > r) swap(l, r);
    CHECK(f.query(p, l, r) == g.query(q, l, r));
  };
  // 像树上合并一样，编号大的并进编号小的，中途拆开再合回去。
  for (int i = m; i >= 1; --i)
  {
    for (int t = rnd(rng, 0, 3); t--;)
    {
      int x = key(), d = rnd(rng, 0, 5) ? 1 : rnd(rng, 1, 1000000);
      record_case(i, x, d);
      a[i] = f.add(a[i], x, d), b[i] = g.add(b[i], x, d);
    }
    int l = key(), r = key(), old_a = a[i], old_b = b[i];
    if (l > r) swap(l, r);
    record_case(i, l, r);
    auto [a1, a2] = f.split(a[i], l, r);
    auto [b1, b2] = g.split(b[i], l, r);
    same(a1, b1), same(a2, b2);
    a[i] = f.merge(a1, a2), b[i] = g.merge(b1, b2);
    same(a[i], b[i]);
    if (Persistent) same(old_a, old_b);
    int j = rnd(rng, 0, i - 1);
    a[j] = f.merge(a[j], a[i]), b[j] = g.merge(b[j], b[i]);
  }
  same(a[0], b[0]);
}

// 总价值上界恰好等于和刚刚超过 2³²-1，检查 32 位表的切换。
void knapsack_limit()
{
  for (int extra : {-1, 0, 1})
    for (int free : {0, 5})
    {
      // 容量 3，单件价值 w，上界是 3w + free。
      int w = 1431655765 - (free > 0) * 2 + extra;
      vector<pair<int, int>> a{{}, {1, w}, {1, w}, {0, free}, {1, w}, {1, w}, {2, w}};
      vector<array<int, 3>> q;
      for (int l = 1; l <= 6; ++l)
        for (int r = l; r <= 6; ++r)
          for (int c = 0; c <= 3; ++c) q.push_back({l, r, c});
      CHECK(fast::range_knapsack(a, q) == range_knapsack(a, q));
    }
}

void edges()
{
  // 没有数、没有询问、窗口比数组长一格。
  CHECK(fast::next_greater({}).empty() && fast::next_greater({0}) == vector{0LL});
  CHECK(fast::dominate_range({}).empty() && fast::dominate_range({0}).size() == 1);
  CHECK(fast::window_extreme({0}, 1, true) == window_extreme({0}, 1, true));
  CHECK(fast::window_extreme({0, 7, 8}, 3, true) == window_extreme({0, 7, 8}, 3, true));
  CHECK(fast::range_knapsack({{}}, {}).empty());
  fast::OfflineConnectivity none(3, 0);
  none.run([](int, const auto&) { CHECK(false); });
  fast::SparseTable empty, one({0, -5}, true);
  empty = one;
  CHECK(empty.arg_query(1, 1) == 1 && empty.query(1, 1) == -5);
  fast::SparseTable2D zero({{}, {0}});
  knapsack_limit();
}

void test()
{
  edges();
  stress("fast_frequency_forest", [](auto& rng) { forest<false>(rng); });
  stress("fast_frequency_forest_persistent", [](auto& rng) { forest<true>(rng); });
  stress("fast_frequency_forest_big",
         [](auto& rng)
         {
           if (rnd(rng, 0, 19)) return;
           big_forest<false>(rng);
           big_forest<true>(rng);
         });
  stress("fast_rollback_dsu",
         [](auto& rng)
         {
           int n = rnd(rng, 1, 30);
           RollbackDsu a(n);
           fast::RollbackDsu b(n);
           for (int q = 0; q < 60; ++q)
           {
             int x = rnd(rng, 1, n), y = rnd(rng, 1, n);
             record_case(n, x, y);
             if (rnd(rng, 0, 7)) CHECK(a.unite(x, y) == b.unite(x, y));
             else
             {
               int t = rnd(rng, 0, a.snapshot());
               a.rollback(t), b.rollback(t);
             }
             CHECK(a.snapshot() == b.snapshot() && a.pairs == b.pairs);
             x = rnd(rng, 1, n), y = rnd(rng, 1, n);
             CHECK(a.same(x, y) == b.same(x, y) && a.size(x) == b.size(x));
           }
         });
  stress("fast_offline_connectivity",
         [](auto& rng)
         {
           int n = rnd(rng, 1, 10), t = rnd(rng, 0, 40), m = rnd(rng, 0, 30);
           OfflineConnectivity a(n, t);
           fast::OfflineConnectivity b(n, t);
           for (int i = 0; t && i < m; ++i)
           {
             int l = rnd(rng, 1, t), r = rnd(rng, 0, 3) ? rnd(rng, l, t) : l - 1;
             int x = rnd(rng, 1, n), y = rnd(rng, 1, n);
             record_case(n, t, l, r, x, y);
             a.add(l, r, x, y), b.add(l, r, x, y);
           }
           // 每个时刻记下点对数和每个点所在组的大小。
           auto run = [&](const auto& s)
           {
             vector<int> v;
             s.run(
                 [&](int i, const auto& d)
                 {
                   v.push_back(i), v.push_back(d.pairs);
                   for (int x = 1; x <= n; ++x)
                     v.push_back(d.size(x)), v.push_back(d.same(x, n));
                 });
             return v;
           };
           auto want = run(a);
           CHECK(ssize(want) == t * (2 * n + 2));
           CHECK(run(b) == want && run(b) == want);
         });
  stress("fast_range_knapsack",
         [](auto& rng)
         {
           int n = rnd(rng, 0, 3) ? rnd(rng, 1, 12) : rnd(rng, 0, 70);
           int c = array{0, 3, 30, 150}[rnd(rng, 0, 3)], v = rnd(rng, 0, max(1LL, c));
           // 总价值在 2³² 上下，两种表都会用到。
           int w = array{3, 100000000, 1000000000}[rnd(rng, 0, 2)];
           vector<pair<int, int>> a(n + 1);
           for (int i = 1; i <= n; ++i)
             a[i] = {rnd(rng, 0, v), rnd(rng, rnd(rng, 0, 1) ? 1 : -w, w)};
           vector<array<int, 3>> q(n ? rnd(rng, 0, 30) : 0);
           for (auto& [l, r, k] : q)
             l = rnd(rng, 1, n), r = rnd(rng, l, n), k = rnd(rng, 0, c);
           record_case(a, q);
           CHECK(fast::range_knapsack(a, q) == range_knapsack(a, q));
         });
  stress("fast_li_chao",
         [](auto& rng)
         {
           int w = array{0, 1, 10, 100, 1000000000}[rnd(rng, 0, 4)];
           int lo = rnd(rng, -w, w), hi = rnd(rng, lo, w);
           int k = array{2, 20, 1000000000}[rnd(rng, 0, 2)];
           bool low = rnd(rng, 0, 1), part = rnd(rng, 0, 1);
           record_case(lo, hi, low);
           LiChao<IntLine> a(lo, hi, low);
           fast::LiChao<IntLine> b(lo, hi, low);
           envelope(rng, a, b, lo, hi, k, part);
           // 默认的浮点直线，数小的时候没有误差。
           if (w > 100) lo = -1000, hi = 1000;
           LiChao<> c(lo, hi, low);
           fast::LiChao<> d(lo, hi, low);
           envelope(rng, c, d, lo, hi, 20, part);
         });
  stress("fast_next_greater",
         [](auto& rng)
         {
           auto a = values(rng, rnd(rng, 0, 40));
           record_case(a);
           CHECK(fast::next_greater(a) == next_greater(a));
           CHECK(fast::dominate_range(a) == dominate_range(a));
         });
  stress("fast_sliding_window",
         [](auto& rng)
         {
           int n = rnd(rng, 1, 40), k = rnd(rng, 1, rnd(rng, 0, 1) ? n : min(n, 4LL));
           auto a = values(rng, n);
           record_case(a, k);
           CHECK(fast::window_extreme(a, k, true) == window_extreme(a, k, true));
           CHECK(fast::window_extreme(a, k, false) == window_extreme(a, k, false));
         });
  stress("fast_sliding_window_2d",
         [](auto& rng)
         {
           int n = rnd(rng, 1, 12), m = rnd(rng, 1, 12);
           int h = rnd(rng, 1, n), w = rnd(rng, 1, m);
           bool low = rnd(rng, 0, 1);
           auto a = grid(rng, n, m);
           record_case(a, h, w, low);
           CHECK(fast::window_extreme_2d(a, h, w, low) ==
                 window_extreme_2d(a, h, w, low));
         });
  stress("fast_sparse_table",
         [](auto& rng)
         {
           // 块长是 1、4、16、64、256，长度要跨过这些分界。
           int n = rnd(rng, 0, 9) ? rnd(rng, 0, 70) : rnd(rng, 250, 270);
           bool low = rnd(rng, 0, 1);
           auto a = values(rng, n);
           record_case(a, low);
           SparseTable s(a, low);
           fast::SparseTable t(a, low);
           for (int q = 0; n && q < 100; ++q)
           {
             int l = rnd(rng, 1, n), r = q ? rnd(rng, l, n) : n;
             if (!q) l = 1;
             CHECK(s.arg_query(l, r) == t.arg_query(l, r) &&
                   s.query(l, r) == t.query(l, r));
           }
         });
  stress("fast_sparse_table_2d",
         [](auto& rng)
         {
           int n = rnd(rng, 0, 20), m = rnd(rng, 1, 20);
           if (!rnd(rng, 0, 5)) n = rnd(rng, 1, 2), m = rnd(rng, 60, 70);
           if (!rnd(rng, 0, 5)) swap(n, m);
           auto a = grid(rng, n, m);
           record_case(a);
           SparseTable2D s(a);
           fast::SparseTable2D t(a);
           for (int q = 0; n && m && q < 100; ++q)
           {
             int x1 = rnd(rng, 1, n), y1 = rnd(rng, 1, m);
             int x2 = q ? rnd(rng, x1, n) : n, y2 = q ? rnd(rng, y1, m) : m;
             if (!q) x1 = y1 = 1;
             CHECK(s.query(x1, y1, x2, y2) == t.query(x1, y1, x2, y2));
           }
         });
  // 下面是大一些的用例，每 20 轮做一次。
  stress("fast_bigger",
         [](auto& rng)
         {
           if (rnd(rng, 0, 19)) return;
           int w = array{50, 1000, 1000000000}[rnd(rng, 0, 2)], low = rnd(rng, 0, 1);
           LiChao<IntLine> a(-w, w, low);
           fast::LiChao<IntLine> b(-w, w, low);
           for (int q = 0; q < 1500; ++q)
           {
             // 切线让很多条都有用，线段有长有短。
             int s = rnd(rng, -w, w), l = rnd(rng, -w, w);
             int r = min(w, l + rnd(rng, 0, array{3LL, 40LL, w}[rnd(rng, 0, 2)]));
             if (!rnd(rng, 0, 4)) l = -w, r = w;
             IntLine f{low ? 2 * s : -2 * s, low ? -s * s : s * s};
             if (rnd(rng, 0, 1)) f = {rnd(rng, -3, 3), rnd(rng, -9, 9)};
             CHECK(a.add(f, l, r) == b.add(f, l, r));
             int x = rnd(rng, 0, 1) ? rnd(rng, l, r) : rnd(rng, -w, w);
             CHECK(a.query(x) == b.query(x));
           }
           int n = rnd(rng, 100, 300), k = rnd(rng, 1, n);
           auto v = values(rng, n);
           CHECK(fast::window_extreme(v, k, low) == window_extreme(v, k, low));
           CHECK(fast::next_greater(v) == next_greater(v));

           // 体积为 0、装不下的物品都有，询问长短不一。
           int c = rnd(rng, 1, 60), big = rnd(rng, 0, 1) ? 1000 : 1000000000;
           vector<pair<int, int>> item(n + 1);
           for (auto& [x, y] : item)
             x = rnd(rng, 0, c * 5 / 4), y = rnd(rng, -big / 9, big);
           vector<array<int, 3>> ask(200);
           for (auto& [l, r, t] : ask)
           {
             l = rnd(rng, 1, n), r = min(n, l + rnd(rng, 0, rnd(rng, 0, 1) ? 3 : n));
             t = rnd(rng, 0, c);
           }
           CHECK(fast::range_knapsack(item, ask) == range_knapsack(item, ask));

           int t = rnd(rng, 1, 200), m = rnd(rng, 1, 40);
           OfflineConnectivity p(m, t);
           fast::OfflineConnectivity q(m, t);
           for (int i = 0; i < 200; ++i)
           {
             int l = rnd(rng, 1, t), r = min(t, l + rnd(rng, 0, 30));
             int x = rnd(rng, 1, m), y = rnd(rng, 1, m);
             p.add(l, r, x, y), q.add(l, r, x, y);
           }
           vector<int> x, y;
           p.run([&](int i, const auto& d) { x.push_back(i * 1000 + d.pairs); });
           q.run([&](int i, const auto& d) { y.push_back(i * 1000 + d.pairs); });
           CHECK(x == y);
         });
}
