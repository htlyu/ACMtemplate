#include "tests/test.hpp"
#include "algo/data_structure/segment_beats.hpp"
#include "algo/data_structure/winning_cards.hpp"
void test() {
    // 中间组以次大值对齐。净增量超出 signed 64，但所有点的实际值都在界内。
    vector<int> a = {0, LLONG_MIN, LLONG_MIN + 2, LLONG_MIN + 3, LLONG_MIN + 5};
    SegmentBeats t(a);
    t.add(1, 4, LLONG_MAX - 5);
    t.add(1, 4, LLONG_MAX - 5);
    t.chmin(1, 4, LLONG_MAX - 7);
    t.add(1, 4, LLONG_MIN);
    t.chmax(1, 4, -11);
    CHECK(t.query(2, 2).history == LLONG_MAX - 9);
    CHECK(t.query(3, 3).history == LLONG_MAX - 8);
    CHECK(t.cap_count(4) == 1 && t.cap_count(3) == 0);
    t.chmin(1, 4, LLONG_MIN);
    t.insert(2, LLONG_MIN);
    CHECK(t.cap_count(2) == 0 && t.cap_count(4) == 2);
    CHECK(t.query(2, 2).history == LLONG_MIN);
    CHECK(t.query(1, 4).sum == (i128)4 * LLONG_MIN);
    // 中间组跨块，最低组被抬高，到达次极值时必须真的合并。
    vector<int> v(66);
    for (int i = 1; i <= 65; ++i)
        v[i] = i % 3 == 0 ? LLONG_MIN : i % 3 == 1 ? LLONG_MAX - 2 : LLONG_MAX;
    SegmentBeats w(v);
    w.chmax(1, 65, 0);
    CHECK(w.query(17, 40).sum == (i128(LLONG_MAX) * 2 - 2) * 8);
    w.chmin(1, 65, LLONG_MAX - 1);
    w.add(1, 65, 1);
    CHECK(w.query(18, 18).mn == 1 && w.query(18, 18).history == 1);
    CHECK(w.query(2, 2).history == LLONG_MAX);
    w.chmin(1, 65, LLONG_MAX - 1);
    CHECK(w.cap_count(2) == 2 && w.cap_count(1) == 0);
    w.chmax(1, 65, LLONG_MAX - 1);
    auto u = w.query(2, 64);
    CHECK(u.mx == u.mn && u.high_count == 63 && u.low_count == 63);
    CHECK(u.sum == (i128(LLONG_MAX) - 1) * 63);
    w.insert(2, LLONG_MIN);
    CHECK(w.query(2, 2).history == LLONG_MIN && w.cap_count(2) == 0);
    // 三张牌分别只限制一项，对所有候选都没有约束。
    int M = LLONG_MAX;
    CHECK(winning_cards(M, M, 2, {{M, 0, 0}, {0, M, 0}, {0, 0, 2}}) == (i128)M * M * 2);
    CHECK(winning_cards(10, 10, 10, {{9, 9, 0}, {9, 0, 9}, {0, 9, 9}}) == 28);
}
