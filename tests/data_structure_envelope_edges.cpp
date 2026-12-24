#include "tests/test.hpp"
#include "algo/data_structure/li_chao_segments.hpp"
#include "algo/data_structure/prefix_dot_product.hpp"
#include "algo/data_structure/visible_slopes.hpp"

void test() {
    int l = LLONG_MIN, r = LLONG_MAX;
    LiChaoSegments t(l, r);
    t.add(l, l, r, r);
    t.add(r, r, l, l);
    t.add(l, r, r, l);
    CHECK(t.query(l) == 3 && t.query(-1) == 3 && t.query(0) == 1 && t.query(r) == 1);
    auto val = t.value(1, l);
    CHECK(val.den == (i128)r - l && val.num == val.den * l);
    t.add(0, l, 0, r);
    CHECK(t.query(0) == 4 && t.query(1) == 1);
    CHECK(prefix_dot_product({{-1, -1, 1, 0}, {-1, 0, 1, 0}, {-1, -1, -1, 1}}) ==
          vector<i128>{-1, -1, 1});
    CHECK(prefix_dot_product({{0, 0, l, l}, {l, l, 1, -1}}) == vector<i128>{0, 0});
    VisibleSlopes s(4);
    s.set(1, 1);
    s.set(3, 3);
    s.set(4, 8);
    CHECK(s.visible() == 2);
    s.set(3, 4);
    CHECK(s.visible() == 3);
    stress("wide_support", [](mt19937_64& rng) {
        vector<array<int, 4>> a(rnd(rng, 1, 50));
        vector<i128> want;
        for (int i = 0; i < ssize(a); ++i) {
            auto [x, y, u, v] = a[i] = {(int)rng(), (int)rng(), (int)rng(), (int)rng()};
            if (u == LLONG_MIN && v == LLONG_MIN) a[i][3] = ++v;
            i128 best = (i128)x * u + (i128)y * v;
            for (int j = 0; j < i; ++j)
                best = max(best, (i128)a[j][0] * u + (i128)a[j][1] * v);
            want.push_back(best);
        }
        record_case(a);
        CHECK(prefix_dot_product(a) == want);
    });
}
