#include "tests/test.hpp"
#include "algo/data_structure/historical_max.hpp"
#include "algo/data_structure/historical_sum.hpp"
#include "algo/data_structure/suffix_cover_sums.hpp"
void test() {
    HistoricalMax h({0, LLONG_MIN, LLONG_MIN + 1});
    h.add(1, 2, LLONG_MAX);
    h.add(1, 2, LLONG_MAX);
    h.assign(1, 2, LLONG_MIN);
    h.add(1, 2, 1);
    CHECK(h.maximum(1, 1) == LLONG_MIN + 1);
    CHECK(h.historical_max(1, 1) == LLONG_MAX - 1);
    CHECK(h.historical_max(2, 2) == LLONG_MAX);
    // 两叶的总和与差均为零，单点历史却恰为 i128 的最小值。
    HistoricalSum two(2);
    for (int i = 0; i < 2; ++i) two.add(1, 2, LLONG_MIN);
    for (int i = 0; i < 2; ++i) two.sample(1, 2, 1LL << 62);
    for (int i = 0; i < 2; ++i) two.add(1, 2, LLONG_MAX);
    two.add(1, 2, 2);
    for (int i = 1; i <= 2; ++i) {
        auto [x, y] = two.query(i, i);
        CHECK(x == 0 && y == numeric_limits<i128>::min());
    }
    for (int n : {1, 2, 3, 4, 8, 9, 10, 80, 81, 82, 728, 729, 730, 59048, 59049, 59050}) {
        HistoricalSum h(n);
        h.sample(1, n, 11);
        h.add(n, n, -12);
        h.sample(1, n, 5);
        h.add(1, n, 4);
        h.sample(n, n, 3);
        auto [s, t] = h.query(1, n);
        CHECK(s == 4 * n - 12 && t == -84);
        CHECK(h.query(n, n).second == -84);
    }
    HistoricalSum clock(3);
    clock.add(1, 1, 1);
    for (int i = 0; i < 3; i++) clock.sample(1, 3, LLONG_MAX);
    CHECK(clock.query(1, 1).second == 3 * i128(LLONG_MAX));
    HistoricalSum s(7);
    for (int v : {LLONG_MAX, -LLONG_MAX}) {
        s.add(1, 7, v);
        s.sample(1, 7, LLONG_MAX);
        s.add(1, 7, -v);
    }
    s.sample(1, 7, LLONG_MAX);
    s.add(2, 7, 1);
    s.sample(2, 3, 8);
    CHECK(s.query(1, 7).second == 16);
    CHECK(s.query(2, 2).second == 8);
    CHECK(s.query(1, 7).first == 6);
    CHECK(suffix_cover_sums({0, 1, 2, 2, 2, 2}, {{1, 5, 1, 5}}) == vector<i128>{45});
    vector<int> a{0, LLONG_MIN, 0, LLONG_MAX, LLONG_MIN, LLONG_MIN};
    auto q = suffix_cover_sums(a, {{4, 5, 1, 3}, {1, 5, 5, 5}, {1, 5, 1, 5}});
    CHECK((q == vector<i128>{0, 17, 38}));
}
