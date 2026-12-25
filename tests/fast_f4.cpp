#include "tests/test.hpp"
#include "algo/data_structure/historical_max.hpp"
#include "algo/data_structure/historical_sum.hpp"
#include "algo/data_structure/persistent_range_add.hpp"
#include "algo/data_structure/range_add_tree.hpp"
#include "algo/data_structure/range_blocks.hpp"
#include "algo/data_structure/segment_beats.hpp"

// 两份同名，优化版放进命名空间才能互相对拍。正常版要先包含。
namespace fast
{
#include "algo/data_structure/historical_max_fast.hpp"
#include "algo/data_structure/historical_sum_fast.hpp"
#include "algo/data_structure/persistent_range_add_fast.hpp"
#include "algo/data_structure/range_add_tree_fast.hpp"
#include "algo/data_structure/range_blocks_fast.hpp"
#include "algo/data_structure/segment_beats_fast.hpp"
} // namespace fast

// 长度多取 3 的幂、16 的倍数附近，正好卡在换分支的地方。
int length(mt19937_64& rng)
{
  int k = rnd(rng, 0, 9);
  if (k <= 4) return rnd(rng, 1, 90);
  if (k == 5) return array{127, 128, 129, 242, 243, 244, 256, 257}[rnd(rng, 0, 7)];
  return array{
      1, 2, 3, 4, 9, 10, 15, 16, 17, 27, 28, 32, 33, 64, 65, 81, 82}[rnd(rng, 0, 16)];
}
// 数值范围：很小时重复值多，也会到正负 10⁹。
int width(mt19937_64& rng)
{
  return array{1, 5, 30, 1000000000}[rnd(rng, 0, 3)];
}
vector<int> random_array(mt19937_64& rng, int n, int w)
{
  vector<int> a(n + 1);
  for (int i = 1; i <= n; ++i) a[i] = rnd(rng, -w, w);
  return a;
}
// 随机一段，常取整个数组、单个点或一直到末尾。
pair<int, int> range(mt19937_64& rng, int n)
{
  int k = rnd(rng, 0, 6);
  if (!k) return {1, n};
  int l = rnd(rng, 1, n);
  return {l, k == 1 ? l : k == 2 ? n : rnd(rng, l, n)};
}
void same(auto&& x, auto&& y)
{
  CHECK(x.sum == y.sum && x.count == y.count && x.history == y.history);
  CHECK(x.mx == y.mx && x.second_max == y.second_max && x.high_count == y.high_count);
  CHECK(x.mn == y.mn && x.second_min == y.second_min && x.low_count == y.low_count);
}

void test()
{
  // 空数组只建不问。空区间按正常版的约定返回。
  for (vector<int> a : {vector<int>{}, vector<int>{0}})
  {
    fast::HistoricalMax h(a);
    fast::RangeBlocks b(a);
    fast::RangeAddTree t(a);
    fast::PersistentRangeAdd p(a);
    t.add(1, 0, 5);
    CHECK(t.sum(1, 0) == 0 && t.maximum(1, 0) == -inf && t.max_right(1, 0, 5) == 0);
  }
  fast::HistoricalSum zero(0);
  fast::SegmentBeats none(0), blank({0});

  stress("fast_historical_max",
         [](auto& rng)
         {
           int n = length(rng), w = width(rng);
           auto a = random_array(rng, n, w);
           record_case(n, a);
           HistoricalMax x(a);
           fast::HistoricalMax y(a);
           for (int q = 0; q < 100; ++q)
           {
             auto [l, r] = range(rng, n);
             int op = rnd(rng, 0, 4), v = rnd(rng, -w, w);
             record_case(op, l, r, v);
             if (op <= 1) x.add(l, r, v), y.add(l, r, v);
             else if (op == 2) x.assign(l, r, v), y.assign(l, r, v);
             else if (op == 3) CHECK(x.maximum(l, r) == y.maximum(l, r));
             else CHECK(x.historical_max(l, r) == y.historical_max(l, r));
           }
           for (int i = 1; i <= n; ++i)
             CHECK(x.maximum(i, i) == y.maximum(i, i) &&
                   x.historical_max(i, i) == y.historical_max(i, i));
         });
  stress("fast_historical_sum",
         [](auto& rng)
         {
           int n = length(rng), w = width(rng);
           record_case(n);
           HistoricalSum x(n);
           fast::HistoricalSum y(n);
           for (int q = 0; q < 100; ++q)
           {
             auto [l, r] = range(rng, n);
             int op = rnd(rng, 0, 2), v = rnd(rng, -w, w), k = rnd(rng, 0, 3);
             // 数值小时，也试一次采样很多遍。
             if (w <= 30 && !rnd(rng, 0, 3)) k = 1000000;
             record_case(op, l, r, v, k);
             if (op == 0) x.add(l, r, v), y.add(l, r, v);
             else if (op == 1) x.sample(l, r, k), y.sample(l, r, k);
             else CHECK(x.query(l, r) == y.query(l, r));
             CHECK(x.query(1, n) == y.query(1, n));
           }
           for (int i = 1; i <= n; ++i) CHECK(x.query(i, i) == y.query(i, i));
         });
  stress("fast_range_add_tree",
         [](auto& rng)
         {
           // positive 为真时数组里始终没有负数，才能问 max_right。
           bool positive = rnd(rng, 0, 1);
           int n = length(rng), w = width(rng);
           auto a = random_array(rng, n, w);
           if (positive)
             for (int& v : a) v = abs(v);
           record_case(n, a);
           RangeAddTree x(a);
           fast::RangeAddTree y(a);
           for (int q = 0; q < 100; ++q)
           {
             auto [l, r] = range(rng, n);
             if (!rnd(rng, 0, 15)) r = l - 1;
             int op = rnd(rng, 0, 4), v = rnd(rng, positive ? 0 : -w, w);
             // 减去这一段的最小值，既试了减法，又保证没有负数。
             if (positive && l <= r && !rnd(rng, 0, 3))
             {
               op = 0, v = -inf;
               for (int i = l; i <= r; ++i) v = max(v, -x.sum(i, i));
             }
             record_case(op, l, r, v);
             if (op == 0) x.add(l, r, v), y.add(l, r, v);
             else if (op == 1) x.set(l, v), y.set(l, v);
             else if (op == 2) CHECK(x.sum(l, r) == y.sum(l, r));
             else if (op == 3) CHECK(x.maximum(l, r) == y.maximum(l, r));
             else if (positive)
             {
               // 预算取在恰好够、差一点、绰绰有余和负数之间。
               int s = x.sum(l, l > r ? r : rnd(rng, l, r)) + rnd(rng, -1, 1);
               for (int k : {s, -1LL, 0LL, inf})
                 CHECK(x.max_right(l, r, k) == y.max_right(l, r, k));
             }
           }
           for (int i = 1; i <= n; ++i) CHECK(x.sum(i, i) == y.sum(i, i));
         });
  stress("fast_range_blocks",
         [](auto& rng)
         {
           int n = length(rng), w = width(rng);
           auto a = random_array(rng, n, w);
           record_case(n, a);
           RangeBlocks x(a);
           fast::RangeBlocks y(a);
           for (int q = 0; q < 100; ++q)
           {
             auto [l, r] = range(rng, n);
             int v = rnd(rng, -w, w);
             record_case(l, r, v);
             if (rnd(rng, 0, 1)) x.add(l, r, v), y.add(l, r, v);
             else
             {
               // 阈值也取某个数的真实值，看相等时有没有多算。
               int i = rnd(rng, l, r), z = x.a[i] + x.tag[x.id(i)];
               for (int k : {v, z, z + 1, inf, -inf})
                 CHECK(x.count_less(l, r, k) == y.count_less(l, r, k));
             }
           }
         });
  stress("fast_segment_beats",
         [](auto& rng)
         {
           int n = length(rng), w = width(rng);
           bool full = rnd(rng, 0, 1);
           auto a = random_array(rng, n, w);
           record_case(n, full, a);
           auto x = full ? SegmentBeats(a) : SegmentBeats(n);
           auto y = full ? fast::SegmentBeats(a) : fast::SegmentBeats(n);
           for (int q = 0; q < 120; ++q)
           {
             auto [l, r] = range(rng, n);
             int op = rnd(rng, 0, 9), v = rnd(rng, -w, w);
             // 限制常取最值、次值和它们的旁边，正好卡在分支的边界。
             auto z = x.query(l, r);
             if (4 <= op && op <= 7 && z.high_count < z.count && rnd(rng, 0, 1))
               v = array{z.mx, z.second_max, z.mn, z.second_min}[rnd(rng, 0, 3)] +
                   rnd(rng, -1, 1);
             record_case(op, l, r, v);
             if (op <= 1) x.insert(l, v), y.insert(l, v);
             else if (op <= 3) x.add(l, r, v), y.add(l, r, v);
             else if (op <= 5) x.chmin(l, r, v), y.chmin(l, r, v);
             else if (op <= 7) x.chmax(l, r, v), y.chmax(l, r, v);
             else if (op == 8) same(x.query(l, r), y.query(l, r));
             else CHECK(x.cap_count(l) == y.cap_count(l));
           }
           same(x.query(1, n), y.query(1, n));
           for (int i = 1; i <= n; ++i)
           {
             same(x.query(i, i), y.query(i, i));
             CHECK(x.cap_count(i) == y.cap_count(i));
           }
         });
  stress("fast_persistent_range_add",
         [](auto& rng)
         {
           // 不给初值时长度可以到 10⁹，此时加数取小一些。
           bool huge = !rnd(rng, 0, 3);
           int n = huge ? rnd(rng, 1, 1000000000) : length(rng);
           int w = huge ? 1000000 : width(rng), versions = 1;
           auto a = random_array(rng, huge ? 0 : n, w);
           bool plain = huge || rnd(rng, 0, 1);
           record_case(n, plain, a);
           auto x = plain ? PersistentRangeAdd(n) : PersistentRangeAdd(a);
           auto y = plain ? fast::PersistentRangeAdd(n) : fast::PersistentRangeAdd(a);
           for (int q = 0; q < 100; ++q)
           {
             auto [l, r] = range(rng, n);
             int t = rnd(rng, 0, versions - 1), v = rnd(rng, 0, 5) ? rnd(rng, -w, w) : 0;
             record_case(t, l, r, v);
             if (rnd(rng, 0, 1))
             {
               CHECK(x.add(t, l, r, v) == versions && y.add(t, l, r, v) == versions);
               ++versions;
             }
             else CHECK(x.sum(t, l, r) == y.sum(t, l, r));
           }
           for (int t = 0; t < versions; ++t) CHECK(x.sum(t, 1, n) == y.sum(t, 1, n));
         });
}
