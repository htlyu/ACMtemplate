#include "tests/test.hpp"
#include "algo/dp/lower_hull.hpp"
#include "algo/dp/monotone_dp.hpp"
#include "algo/dp/top_k_penalty.hpp"
#include "algo/dp/equal_pairs.hpp"

void test() {
    CHECK(top_k_penalty({}) == vector<i128>({0}));
    CHECK(top_k_penalty({{LLONG_MAX, -1}})[1] == static_cast<i128>(LLONG_MAX) + 1);
    {
        int n = 200000;
        vector<pair<int, int>> a(n, {LLONG_MIN, LLONG_MAX});
        auto ans = top_k_penalty(a);
        for (int k = 1; k <= n; ++k)
            CHECK(ans[k] == static_cast<i128>(k) * LLONG_MIN - LLONG_MAX);
        for (int i = 0; i < n; ++i) a[i] = {2 * i, i};
        ans = top_k_penalty(a);
        for (int k = 1; k <= n; ++k) CHECK(ans[k] == k * (2 * n - k - 1) - (n - 1));
    }
    for (int n : {63, 64, 65, 127, 128, 129, 255, 256, 257}) {
        vector<pair<int, int>> a;
        for (int i = 0; i < n; i++) a.emplace_back(i < n / 2 ? LLONG_MIN : LLONG_MAX, i);
        auto score = top_k_penalty(a);
        for (int k = 1; k <= n; k++) {
            i128 want = numeric_limits<i128>::min();
            for (int j = k; j <= n; j++) {
                int big = max(0LL, j - n / 2);
                int b = min(k, big);
                want = max(want, i128(b) * LLONG_MAX + i128(k - b) * LLONG_MIN - (j - 1));
            }
            CHECK(score[k] == want);
        }
    }
    CHECK(min_equal_pairs({0}, 0) == 0);
    CHECK(!min_equal_pairs({0, 1}, 2));
    CHECK(!min_equal_pairs({0, 1, 1}, 0));
    CHECK(min_equal_pairs({0, 3, 3, 3}, 1) == 3);
    CHECK(min_equal_pairs({0, 3, 3, 3}, 2) == 1);
    CHECK(min_equal_pairs({0, 0, 0, 1, 0, 0}, 3) == 1);
    // 每种值都能均分，两个相邻的等值对却不能同时切断。
    CHECK(min_equal_pairs({0, 1, 1, 2, 2}, 2) == 1);
    for (int n : {20, 100000}) {
        vector<int> a(n + 1);
        for (int i = 1; i <= n; ++i) a[i] = (i - 1) / 2;
        for (int k : {2LL, n / 6, n / 3, n / 2, n - 1})
            CHECK(min_equal_pairs(a, k) == max(0LL, n / 2 - k + 1));
        fill(a.begin(), a.end(), LLONG_MIN);
        for (int k : {2LL, n / 2 + 1, n - 1, 512LL}) {
            if (k > n) continue;
            int t = n / k;
            CHECK(min_equal_pairs(a, k) == k * t * (t - 1) / 2 + n % k * t);
        }
    }
    {
        constexpr i128 hi = numeric_limits<i128>::max(), lo = numeric_limits<i128>::min();
        LowerHull h;
        h.add(0, lo);
        h.add(1, hi);
        CHECK(h.query(hi) == lo);
        h.add(1, lo);
        CHECK(h.query(lo) == lo);
        LowerHull cancel;
        cancel.add(2, hi);
        CHECK(cancel.query(hi) == -hi);
        cancel.add(2, 0);
        CHECK(cancel.query(0) == 0);
        LowerHull wide;
        wide.add(LLONG_MIN, hi);
        wide.add(LLONG_MAX, lo);
        CHECK(wide.query(-1) == lo + LLONG_MAX);
        CHECK(wide.query(0) == lo);
        LowerHull full;
        full.add(lo, hi);
        full.add(hi, lo);
        CHECK(full.query(-1) == -1);
        CHECK(full.query(0) == lo);
        LowerHull flat;
        flat.add(lo, lo);
        flat.add(hi, hi);
        CHECK(flat.query_increasing(0) == lo);
        CHECK(flat.query_increasing(1) == 0);
        CHECK(flat.query_increasing(2) == -hi);
        // 过期表头未搬走，插入同 x 低点会把所有活点弹光。
        LowerHull rebuilt;
        for (int i = 0; i < 6; ++i) rebuilt.add(i, i * i);
        CHECK(rebuilt.query_increasing(3) == -2);
        rebuilt.add(5, -100);
        CHECK(rebuilt.query(3) == -115);
        rebuilt.add(6, -91);
        CHECK(rebuilt.query(8) == -140);
        CHECK(rebuilt.query_increasing(10) == -151);
        CHECK(rebuilt.query(10) == -151);
    }
    stress("lower_hull", [](mt19937_64& rng) {
        int x = -50, slope = -100;
        vector<pair<int, int>> points;
        LowerHull hull, monotone;
        auto naive = [&](int k) {
            i128 best = numeric_limits<i128>::max();
            for (auto [a, b] : points) best = min(best, b - static_cast<i128>(k) * a);
            return best;
        };
        for (int step = 0; step < 70; ++step) {
            x += rnd(rng, 0, 3);
            int y = rnd(rng, -80, 80);
            slope += rnd(rng, 0, 3);
            points.emplace_back(x, y);
            hull.add(x, y);
            monotone.add(x, y);
            int k = rnd(rng, -100, 100);
            CHECK(hull.query(k) == naive(k));
            CHECK(monotone.query_increasing(slope) == naive(slope));
        }
    });

    for (int mode : {0, 1, 2}) {
        int n = 320001, calls = 0;
        auto [f, p] = monotone_dp(n, [&](int j, int i) -> i128 {
            CHECK(0 <= j && j < i && i <= n);
            ++calls;
            int d = mode == 0 ? 0 : mode == 1 ? j - i / 3 : j;
            return i128(d) * d * (i128(1) << 67);
        });
        CHECK(calls <= 13 * n);
        for (int i = 1; i <= n; ++i) {
            CHECK(f[i] == 0 && p[i] == (mode == 0 ? i - 1 : mode == 1 ? i / 3 : 0));
        }
    }

    stress("monotone_dp", [](mt19937_64& rng) {
        int n = rnd(rng, 0, 60), target = rnd(rng, -3, 25), fee = rnd(rng, -5, 8);
        vector<int> s(n + 1), dp(n + 1);
        for (int i = 1; i <= n; ++i) s[i] = s[i - 1] + rnd(rng, 0, 4);
        auto cost = [&](int j, int i) {
            CHECK(j < i);
            int len = s[i] - s[j] - target;
            return len * len + fee;
        };
        auto [opt, prev] = monotone_dp(n, cost);
        for (int i = 1; i <= n; ++i) {
            dp[i] = LLONG_MAX;
            int best = -1;
            for (int j = 0; j < i; ++j)
                if (auto v = dp[j] + cost(j, i); v <= dp[i]) dp[i] = v, best = j;
            CHECK(prev[i] == best);
            CHECK(opt[i] == dp[i]);
            CHECK(prev[i] < i && opt[prev[i]] + cost(prev[i], i) == opt[i]);
        }
    });

    stress("top_k_penalty", [](mt19937_64& rng) {
        int n = rnd(rng, 1, 11);
        vector<pair<int, int>> a(n);
        auto value = [&] {
            int x = rnd(rng, -6, 6);
            return x == -6 ? LLONG_MIN : x == 6 ? LLONG_MAX : x;
        };
        for (auto& [x, y] : a) x = value(), y = value();
        record_case(a);
        vector<i128> best(n + 1, numeric_limits<i128>::lowest());
        best[0] = 0;
        for (u64 s = 1; s < (1ULL << n); ++s) {
            i128 sum = 0;
            int b = LLONG_MIN;
            for (int i = 0; i < n; ++i)
                if (s >> i & 1) sum += a[i].first, b = max(b, a[i].second);
            int k = popcount(s);
            best[k] = max<i128>(best[k], sum - b);
        }
        CHECK(top_k_penalty(a) == best);
    });

    stress("equal_pairs", [](mt19937_64& rng) {
        int n = rnd(rng, 1, 28), k = rnd(rng, 1, n);
        vector<int> a(n + 1);
        for (int i = 1; i <= n; ++i) a[i] = rnd(rng, -2, 2);
        vector cost(n + 1, vector<int>(n + 1));
        for (int i = 1; i <= n; ++i)
            for (int j = i; j <= n; ++j) {
                cost[i][j] = cost[i][j - 1];
                for (int x = i; x < j; ++x) cost[i][j] += a[x] == a[j];
            }
        vector dp(k + 1, vector<int>(n + 1, 1000000));
        dp[0][0] = 0;
        for (int t = 1; t <= k; ++t)
            for (int i = t; i <= n; ++i)
                for (int j = t - 1; j < i; ++j)
                    dp[t][i] = min(dp[t][i], dp[t - 1][j] + cost[j + 1][i]);
        CHECK(min_equal_pairs(a, k) == dp[k][n]);
    });
}
