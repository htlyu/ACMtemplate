#include "tests/test.hpp"
#include "algo/data_structure/rectangle_union.hpp"
#include "algo/data_structure/unique_subarrays.hpp"
void test() {
    const int L = LLONG_MIN, R = LLONG_MAX;
    u128 full = ULLONG_MAX;
    CHECK(rectangle_union_area({{R, L, L, R}}) == full * full);
    CHECK(rectangle_union_area(
              {{L, L, -1, R}, {0, R, -1, L}, {R, L, 0, R}, {R, L, 0, R}, {L, L, L, R}}) ==
          full * full);
    vector<array<int, 4>> same(65537, {L, 0, R, 1});
    CHECK(rectangle_union_area(same) == full);
    for (int n : {63, 64, 65, 2047, 2048, 2049}) {
        vector<int> a(n + 1);
        for (int d : {1LL, 2LL, n / 2, n}) {
            for (int i = 1; i <= n; ++i) a[i] = (i % d) * (n + 1);
            int m = min(n, 2 * d - 1);
            CHECK(unique_subarrays(a) == m * (2 * n - m + 1) / 2);
        }
    }
}
