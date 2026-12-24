#include "tests/test.hpp"
#include "algo/graph/range_sat.hpp"
#include "algo/graph/two_sat.hpp"

void test() {
    // 同一行、同一列都必须互斥，末行不满、嵌套乘积、重文字不能遗漏。
    for (int k : {0, 1, 7, 8, 9, 10, 49, 50, 64, 65, 257, 1000}) {
        vector<int> group(k);
        iota(group.begin(), group.end(), 1LL);
        TwoSat s(k);
        s.at_most_one(group);
        if (!k) {
            CHECK(s.solve() == vector<int>{0});
            continue;
        }
        s.force(1);
        auto answer = s.solve();
        CHECK(answer && (*answer)[1] && ranges::count(*answer, 1LL) == 1);
        CHECK(s.solve() == answer);
        if (k > 1) {
            s.force(k);
            CHECK(!s.solve());
        }
    }
    {
        TwoSat s(1);
        int x = s.new_variable(3);
        RangeSat ranges(s, {0, x, x + 1, -(x + 2)});
        int later = s.new_variable(5);
        ranges.imply(1, 2, 3);
        s.force(1);
        s.force(-x);
        s.force(later + 4);
        CHECK(s.solve() == vector<int>({0, 1}));
        s.force(x + 2);
        CHECK(!s.solve());
    }
    {
        TwoSat s(1);
        bool rejected = false;
        try {
            s.new_variable(INT32_MAX / 2);
        } catch (const length_error&) {
            rejected = true;
        }
        CHECK(rejected && s.solve().has_value());
    }

    stress("sat_product", [](mt19937_64& rng) {
        int n = rnd(rng, 1, 8), m = rnd(rng, 1, 35), k = rnd(rng, 0, 90);
        int want = rnd(rng, 0, (1LL << n) - 1);
        auto truth = [&](int mask, int x) {
            return ((mask >> (abs(x) - 1)) & 1) == (x > 0);
        };
        auto literal = [&](bool yes) {
            int i = rnd(rng, 1, n);
            return truth(want, i) == yes ? i : -i;
        };
        int only = rnd(rng, 0, k);
        vector<int> group(k), a(m + 1);
        for (int i = 0; i < k; ++i) group[i] = literal(i == only);
        for (int i = 1; i <= m; ++i) a[i] = literal(rnd(rng, 0, 1));
        int l = rnd(rng, 1, m), r = rnd(rng, l - 1, m);
        int p = literal(false), q = literal(rnd(rng, 0, 1));
        record_case(n, group, a, p, l, r, q);
        TwoSat s(n);
        s.at_most_one(group);
        RangeSat ranges(s, a);
        ranges.imply(p, l, r);
        auto test_assignment = [&](int mask, bool forced) {
            if (forced && !truth(mask, q)) return false;
            int cnt = 0;
            for (int x : group) cnt += truth(mask, x);
            if (cnt > 1) return false;
            if (truth(mask, p))
                for (int i = l; i <= r; ++i)
                    if (!truth(mask, a[i])) return false;
            return true;
        };
        for (bool force : {false, true}) {
            if (force) s.force(q);
            auto ans = s.solve();
            CHECK(ans == s.solve());
            bool exists = false;
            for (int mask = 0; mask < 1LL << n; ++mask)
                exists |= test_assignment(mask, force);
            CHECK(ans.has_value() == exists);
            if (ans) {
                CHECK(ssize(*ans) == n + 1 && !(*ans)[0]);
                int mask = 0;
                for (int i = 1; i <= n; ++i) mask |= (*ans)[i] << (i - 1);
                CHECK(test_assignment(mask, force));
            }
        }
        int extra = s.new_variable();
        s.force(extra);
        s.force(-extra);
        CHECK(!s.solve());
    });
}
