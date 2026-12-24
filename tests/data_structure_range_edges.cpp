#include "tests/test.hpp"
#include "algo/data_structure/range_blocks.hpp"
#include "algo/data_structure/range_mode.hpp"
void test() {
    const int lo = LLONG_MIN, hi = LLONG_MAX;
    vector<int> a{hi, lo, 3, hi, hi, -1, 0, 1, lo, lo};
    vector<i128> ref(a.begin(), a.end());
    RangeBlocks f(a);
    for (auto [l, r, x] : vector<array<int, 3>>{{1, 9, lo},
                                                {2, 6, hi},
                                                {3, 8, lo},
                                                {1, 3, hi},
                                                {7, 9, -1},
                                                {4, 4, 0},
                                                {4, 7, hi},
                                                {1, 9, hi}}) {
        f.add(l, r, x);
        for (int i = l; i <= r; ++i) ref[i] += x;
        for (int i = 1; i <= 9; ++i)
            for (int bound : {lo, -1LL, 0LL, 1LL, hi}) {
                int cnt = 0;
                for (int j = i; j <= 9; ++j) {
                    cnt += ref[j] < bound;
                    CHECK(f.count_less(i, j, bound) == cnt);
                }
            }
    }
    const RangeMode mode({hi, 0, 0, 1, 0, 0, 1, 1});
    CHECK(mode.query(1, 7) == 0);
    CHECK(mode.query(3, 7) == 1);
    CHECK(mode.query(3, 6) == 0);
    const RangeMode tie({0, hi, lo, hi, lo, -1, -1});
    CHECK(tie.query(1, 6) == lo);
    CHECK(tie.query(3, 6) == -1);
}
