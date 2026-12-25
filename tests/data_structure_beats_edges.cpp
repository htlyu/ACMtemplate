#include "tests/test.hpp"
#include "algo/data_structure/segment_beats.hpp"
#include "algo/data_structure/winning_cards.hpp"
void test()
{
  // 数值贴着正负 10⁹。先整体抬到最高，压低，再整体降回最低。
  const int hi = 1e9, lo = -hi - 1;
  vector<int> a = {0, lo, lo + 2, lo + 3, lo + 5};
  SegmentBeats t(a);
  t.add(1, 4, hi - 5);
  t.add(1, 4, hi - 5);
  t.chmin(1, 4, hi - 7);
  t.add(1, 4, lo);
  t.chmax(1, 4, -11);
  CHECK(t.query(2, 2).history == hi - 9);
  CHECK(t.query(3, 3).history == hi - 8);
  CHECK(t.cap_count(4) == 1 && t.cap_count(3) == 0);
  t.chmin(1, 4, lo);
  t.insert(2, lo);
  CHECK(t.cap_count(2) == 0 && t.cap_count(4) == 2);
  CHECK(t.query(2, 2).history == lo);
  CHECK(t.query(1, 4).sum == 4 * lo);
  // 中间组跨块，最低组被抬高，到达次极值时必须真的合并。
  vector<int> v(66);
  for (int i = 1; i <= 65; ++i) v[i] = i % 3 == 0 ? lo : i % 3 == 1 ? hi - 2 : hi;
  SegmentBeats w(v);
  w.chmax(1, 65, 0);
  CHECK(w.query(17, 40).sum == (hi * 2 - 2) * 8);
  w.chmin(1, 65, hi - 1);
  w.add(1, 65, 1);
  CHECK(w.query(18, 18).mn == 1 && w.query(18, 18).history == 1);
  CHECK(w.query(2, 2).history == hi);
  w.chmin(1, 65, hi - 1);
  CHECK(w.cap_count(2) == 2 && w.cap_count(1) == 0);
  w.chmax(1, 65, hi - 1);
  auto u = w.query(2, 64);
  CHECK(u.mx == u.mn && u.high_count == 63 && u.low_count == 63);
  CHECK(u.sum == (hi - 1) * 63);
  w.insert(2, lo);
  CHECK(w.query(2, 2).history == lo && w.cap_count(2) == 0);
  // 三张牌分别只限制一项，对所有候选都没有约束。
  int M = 1000000000;
  CHECK(winning_cards(M, M, 2, {{M, 0, 0}, {0, M, 0}, {0, 0, 2}}) == M * M * 2);
  CHECK(winning_cards(10, 10, 10, {{9, 9, 0}, {9, 0, 9}, {0, 9, 9}}) == 28);
}
