#include "tests/test.hpp"
#include "algo/data_structure/range_add_tree.hpp"
#include "algo/data_structure/binary_assign_tree.hpp"

static void extremes() {
    // [4,5] 同属右子树。若根分界按 4/1 切，这个合法序列会让兄弟差越界。
    RangeAddTree uneven(vector<int>(6));
    for (int i : {4, 5}) {
        uneven.add(i, 5, LLONG_MIN);
        uneven.add(i, 5, -LLONG_MAX);
    }
    i128 width = numeric_limits<u64>::max();
    CHECK(uneven.sum(5, 5) == -2 * width);
    CHECK(uneven.sum(1, 5) == -3 * width && uneven.maximum(1, 5) == 0);
    RangeAddTree empty({}), dummy({0});
    for (auto* p : {&empty, &dummy}) {
        p->add(1, 0, LLONG_MAX);
        CHECK(p->sum(1, 0) == 0 && p->maximum(1, 0) == LLONG_MIN);
        CHECK(p->max_right(1, 0, numeric_limits<i128>::min()) == 0);
    }
    // 整段加只改变根最大值。直接构造最终和能放下而两倍最大值越界的状态。
    RangeAddTree shifted({0, 0, -17});
    shifted.mx = (i128(1) << 126) + 3;
    i128 limit = numeric_limits<i128>::max() - 10;
    CHECK(shifted.sum(1, 2) == limit);
    CHECK(shifted.max_right(1, 2, limit) == 2);
    CHECK(shifted.max_right(1, 2, limit - 1) == 1);

    // 原约定中局部量可表示，真实叶子曾暂时低于 LLONG_MIN。
    RangeAddTree below({0, LLONG_MIN, 0});
    below.add(1, 2, -1);
    below.set(2, 0);
    CHECK(below.sum(1, 2) == (i128)LLONG_MIN - 1);
    RangeAddTree low({0, LLONG_MIN, 0});
    low.add(1, 2, LLONG_MIN);
    low.set(2, -1);
    CHECK(low.sum(1, 2) == 2 * (i128)LLONG_MIN - 1);
    CHECK(low.maximum(1, 2) == -1);
    RangeAddTree none({}), tiny({0});
    RangeAddTree t({0, LLONG_MAX, LLONG_MIN, 0, LLONG_MAX, 0});
    CHECK(t.sum(1, 2) == -1 && t.maximum(2, 2) == LLONG_MIN);
    t.set(2, LLONG_MAX);
    CHECK(t.sum(1, 5) == (i128)3 * LLONG_MAX);
    CHECK(t.max_right(2, 5, LLONG_MAX) == 3);
    t.add(1, 5, LLONG_MIN);
    t.set(1, LLONG_MAX);
    t.add(1, 5, 0);
    CHECK(t.maximum(1, 5) == LLONG_MAX && t.maximum(3, 3) == LLONG_MIN);
    t.set(2, LLONG_MIN);
    CHECK(t.sum(1, 5) == (i128)LLONG_MIN * 2 - 2);
    t.set(1, LLONG_MIN);
    t.add(1, 5, LLONG_MAX);
    t.add(1, 3, 1);
    CHECK(t.sum(1, 3) == 0);
    CHECK(t.max_right(1, 3, numeric_limits<i128>::min()) == 0);
    CHECK(t.max_right(2, 3, 0) == 3);
    CHECK(t.max_right(2, 3, -1) == 1);
    // 父子分支一起消失后重建。曾有候选重复回收仍在使用的孩子。
    BinaryAssignTree a(3);
    a.assign(2, 2, 0);
    a.assign(1, 3, 0);
    for (int i = 0; i < 10000; ++i) {
        a.assign(2, 2, 1);
        CHECK(a.sum(1, 3) == 1 && a.sum(2, 2) == 1);
        a.assign(1, 3, 0);
        CHECK(!a.total());
    }
    CHECK(a.tr.size() <= 5);
    BinaryAssignTree t5(5);
    t5.assign(2, 2, 0);
    t5.assign(1, 5, 0);
    t5.assign(2, 2, 1);
    t5.assign(4, 4, 1);
    CHECK(t5.total() == 2 && t5.sum(1, 2) == 1 && t5.sum(3, 4) == 1);
    for (int i = 1; i <= 5; i++) CHECK(t5.sum(i, i) == (i % 2 == 0));
    BinaryAssignTree b(LLONG_MAX, 0);
    b.assign(1, LLONG_MAX, 1);
    b.assign(2, LLONG_MAX - 1, 0);
    b.assign(1, 1, 0);
    CHECK(b.total() == 1 && b.sum(LLONG_MAX, LLONG_MAX) == 1);
    b.assign(1, 2, 1);
    CHECK(b.total() == 3);
    b.assign(2, LLONG_MAX, 1);
    CHECK(b.total() == LLONG_MAX);
}
void test() {
    extremes();
    stress("range_ends", [&](mt19937_64& rng) {
        int n = rnd(rng, 1, 80), positive = rnd(rng, 0, 1);
        auto value = [&] {
            int v = rnd(rng, 0, 4);
            if (v == 0) return 0LL;
            if (v == 1) return LLONG_MAX;
            if (v == 2 && !positive) return LLONG_MIN;
            return positive ? (int)(rng() >> 1) : (int)rng();
        };
        vector<int> a(n + 1);
        for (auto& x : a) x = value();
        record_case(positive, a);
        auto copy = a;
        RangeAddTree t(copy);
        copy.clear();
        for (int q = 0; q < 80; ++q) {
            int l = rnd(rng, 1, n), r = rnd(rng, l, n);
            if (q % 9 == 0) l = 1, r = n;
            if (q % 4 == 1) {
                t.set(l, a[l] = value());
            } else {
                i128 v = value();
                for (int i = l; i <= r; ++i)
                    v = clamp(v, (i128)(positive ? 0 : LLONG_MIN) - a[i],
                              (i128)LLONG_MAX - a[i]);
                t.add(l, r, v);
                for (int i = l; i <= r; ++i) a[i] += v;
            }
            for (int z = 0; z < 2; ++z) {
                if (z) l = rnd(rng, 1, n), r = rnd(rng, l, n);
                i128 s = 0;
                int x = LLONG_MIN;
                for (int i = l; i <= r; ++i) s += a[i], x = max(x, a[i]);
                CHECK(t.sum(l, r) == s && t.maximum(l, r) == x);
                if (positive) {
                    i128 budget = q % 4 ? s * rnd(rng, 0, 10) / 10 : -1;
                    int j = l;
                    while (j <= r && a[j] <= budget) budget -= a[j++];
                    CHECK(t.max_right(l, r, q % 4 ? 0 : -1) ==
                          (q % 4 ? find_if(a.begin() + l, a.begin() + r + 1,
                                           [](int x) { return x; }) -
                                       a.begin() - 1
                                 : l - 1));
                    i128 spent = accumulate(a.begin() + l, a.begin() + j, i128(0));
                    CHECK(t.max_right(l, r, budget + spent) == j - 1);
                }
            }
        }
    });
    stress("long_binary_assign", [&](mt19937_64& rng) {
        int n = rnd(rng, 0, 1) ? LLONG_MAX : rnd(rng, 1, 88), init = rnd(rng, 0, 1);
        vector<array<int, 3>> ops(65);
        vector<int> cuts{0, n};
        for (auto& [l, r, v] : ops) {
            l = rnd(rng, 1, n);
            r = rnd(rng, 1, n);
            if (l > r) swap(l, r);
            if (rnd(rng, 0, 3) == 0) l = 1;
            if (rnd(rng, 0, 3) == 0) r = n;
            if (rnd(rng, 0, 3) == 0) l = r;
            v = rnd(rng, 0, 1);
            cuts.push_back(l - 1);
            cuts.push_back(r);
        }
        record_case(n, init, ops);
        ranges::sort(cuts);
        cuts.erase(unique(cuts.begin(), cuts.end()), cuts.end());
        vector<int> bits(cuts.size(), init);
        BinaryAssignTree t(n, init);
        for (int q = 0; q < ssize(ops); ++q) {
            auto [l, r, v] = ops[q];
            t.assign(l, r, v);
            for (int i = 1; i < ssize(cuts); ++i)
                if (l <= cuts[i] && cuts[i] <= r) bits[i] = v;
            auto [x, y, ignored] = ops[rnd(rng, 0, ops.size() - 1)];
            CHECK(ssize(t.tr) <= 2 * (q + 1) + 1);
            int total = 0, inside = 0;
            for (int i = 1; i < ssize(cuts); ++i) {
                int len = bits[i] * (cuts[i] - cuts[i - 1]);
                total += len;
                if (x <= cuts[i] && cuts[i] <= y) inside += len;
            }
            auto size = t.tr.size();
            CHECK(t.total() == total && t.sum(x, y) == inside);
            CHECK(t.sum(l, r) == v * (r - l + 1));
            CHECK(t.tr.size() == size);
        }
    });
}
