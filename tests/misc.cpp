#include "tests/test.hpp"
#include "algo/misc/kth_smallest.hpp"
#include "algo/misc/inversions.hpp"
#include "algo/misc/fractional.hpp"
#include "algo/misc/ratio_route.hpp"
#include "algo/misc/ternary_search.hpp"
#include "algo/misc/argmin_int.hpp"
#include "algo/misc/subset_count.hpp"
#include "algo/misc/merge_intervals.hpp"

void test() {
    CHECK(max_ratio({{LLONG_MAX, 1}, {-LLONG_MAX, 1}}, 2) == 0);
    CHECK(max_ratio({{LLONG_MAX, 1}, {-LLONG_MAX, 1}, {LLONG_MIN, 2}}, 2) == 0);
    {
        constexpr int h = LLONG_MAX;
        CHECK(max_ratio({{h, 1}, {1 - h, 2}, {1 - h, 1}}, 2) == .5L);
        CHECK(max_ratio({{h, 4}, {2 - h, 4}, {2 - h, 5}}, 2) == .25L);
        auto [zero, stops] = min_ratio_route({0, 2, -(6LL << 60), LLONG_MIN, 4},
                                             {1, 1, h - 4, h - 4, 1}, 2);
        CHECK(zero == 0 && stops == vector<int>({1, 4}));
        auto [v, path] = min_ratio_route(
            {0, 11, -1934610672513546853LL, 7634581547281313183LL, 12},
            {1, 10292750190LL, 9054369573788163912LL, 9091642442940495605LL, 1}, 11);
        CHECK(path == vector<int>({1, 4}) && abs(v * 10292750191.L - sqrtl(10)) < 1e-14L);
    }
    vector<int> empty;
    CHECK(count_inversions(empty) == 0 && !kth_smallest(empty, 1, 0, 0));
    {
        vector<int> a{11, 1, 0, 22};
        auto b = a;
        CHECK(!kth_smallest(a, LLONG_MIN, 0, LLONG_MAX));
        CHECK(!kth_smallest(a, 1, LLONG_MAX, 1));
        CHECK(!kth_smallest(a, 2, 1, LLONG_MIN));
        CHECK(a == b);
        CHECK(kth_smallest(a, 1, 2, 1) == 0);
        for (int n : {127LL, 128LL, 255LL, 256LL, 257LL, 65537LL}) {
            a.assign(n + 3, 41);
            for (int i = 1; i <= n; ++i)
                a[i + 1] = i % 13 == 0 ? LLONG_MIN : i % 7 == 0 ? LLONG_MAX : i % 23 - 11;
            b = a;
            sort(b.begin() + 2, b.end() - 1);
            for (int k : {1LL, n / 2, n}) {
                auto v = a;
                CHECK(kth_smallest(v, 2, n + 1, k) == b[k + 1]);
                CHECK(v[k + 1] == b[k + 1]);
                for (int i = 1; i <= n; ++i)
                    CHECK(i < k ? v[i + 1] <= b[k + 1] : v[i + 1] >= b[k + 1]);
                sort(v.begin() + 2, v.end() - 1);
                CHECK(v == b);
            }
        }
    }
    {
        int n = 200000;
        vector<int> a(n + 2);
        for (int i = 1; i <= n; ++i) a[i] = (n - i) / 5;
        a[n + 1] = LLONG_MAX;
        CHECK(count_inversions(a) == n * (n - 5) / 2);
        CHECK(is_sorted(a.begin() + 1, a.end()));
        CHECK(count_inversions(a) == 0);
    }
    for (int n : {128, 4096, 200000}) {
        vector<int> a{LLONG_MAX};
        for (int i = 0; i < n; ++i) a.push_back(1 + i % 2);
        int k = n / 2;
        CHECK(count_inversions(a) == k * (k - 1) / 2);
        CHECK(is_sorted(a.begin() + 1, a.end()) && a[0] == LLONG_MAX);
        for (int i = 0; i < n; ++i) a[i + 1] = -1 - i % 2;
        for (int j = 1; j <= 62; ++j) a.push_back(-1 - (1LL << j));
        a.push_back(LLONG_MAX);
        CHECK(count_inversions(a) == k * (k + 1) / 2 + 62 * n + 62 * 61 / 2);
        CHECK(is_sorted(a.begin() + 1, a.end()) && a[0] == LLONG_MAX);
        CHECK(count_inversions(a) == 0);
    }
    {
        int k = 256, n = 100000;
        vector<int> a{LLONG_MIN};
        for (int j = 62; j >= 1; --j)
            for (int i = 0; i < k; ++i) a.push_back((1LL << j) + i % 2);
        for (int i = 0; i < n; ++i) a.push_back(i % 2);
        auto inner = [](int m) { return m / 2 * (m / 2 - 1) / 2; };
        CHECK(count_inversions(a) ==
              inner(n) + 62 * inner(k) + 62 * 61 / 2 * k * k + n * 62 * k);
        CHECK(a[0] == LLONG_MIN && is_sorted(a.begin() + 1, a.end()));
    }
    CHECK(count_subsets_leq({}, 0) == 1);
    CHECK(count_subsets_leq({0, LLONG_MIN, LLONG_MAX}, -1) == 2);
    {
        CHECK(count_subsets_leq({17}, LLONG_MIN) == 0);
        CHECK(count_subsets_leq({17, 5, -7}, -2) == 2);
        vector<int> a(63);
        CHECK(count_subsets_leq(a, 0) == 1LL << 62);
        CHECK(count_subsets_leq(a, -1) == 0);
        auto choose = [](int n, int k) {
            i128 v = 1;
            for (int i = 1; i <= k; i++) v = v * (n - i + 1) / i;
            return v;
        };
        i128 mid = choose(62, 31);
        for (int i = 1; i <= 62; ++i) a[i] = 1;
        CHECK(count_subsets_leq(a, 31) == ((1LL << 62) + mid) / 2);
        for (int i = 1; i <= 62; ++i) a[i] = i <= 31 ? LLONG_MAX : -LLONG_MAX;
        CHECK(count_subsets_leq(a, 0) == ((1LL << 62) + mid) / 2);
        CHECK(count_subsets_leq(a, -1) == ((1LL << 62) - mid) / 2);
        for (int i = 1; i <= 62; i++) a[i] = LLONG_MIN;
        CHECK(count_subsets_leq(a, LLONG_MIN) == (1LL << 62) - 1);
        a.resize(41);
        for (int i = 1; i <= 40; i++) a[i] = 1LL << (i - 1);
        CHECK(count_subsets_leq(a, (1LL << 39) - 1) == 1LL << 39);
    }
    CHECK(merge_intervals({}).empty());
    {
        using List = vector<pair<int, int>>;
        CHECK(merge_intervals({{1, 1}, {3, 3}, {1, 3}}) == List({{1, 3}}));
        CHECK(merge_intervals({{1, 10}, {12, 12}, {5, 6}}) == List({{1, 10}, {12, 12}}));
        List a;
        for (int i = 240000; i; i--) a.emplace_back(i, i);
        auto b = merge_intervals(a);
        ranges::reverse(a);
        CHECK(a == b);
        a.emplace_back(LLONG_MIN, LLONG_MAX);
        CHECK(merge_intervals(move(a)) == List({{LLONG_MIN, LLONG_MAX}}));
    }
    CHECK(merge_intervals({{LLONG_MIN, -1}, {-1, LLONG_MAX}}) ==
          vector<pair<int, int>>({{LLONG_MIN, LLONG_MAX}}));
    CHECK(argmin_int(LLONG_MIN, LLONG_MAX, [](int x) { return x; }) == LLONG_MIN);
    CHECK(argmin_int(LLONG_MIN, LLONG_MAX, [](int x) { return -static_cast<i128>(x); }) ==
          LLONG_MAX);
    for (int x : {LLONG_MIN, LLONG_MIN + 1, -1LL, 0LL, 1LL, LLONG_MAX - 1, LLONG_MAX}) {
        set<int> seen;
        int best = argmin_int(LLONG_MIN, LLONG_MAX, [&](int i) {
            CHECK(seen.insert(i).second);
            return abs(i128(i) - x);
        });
        CHECK(best == x && seen.size() <= 92);
        seen.clear();
        CHECK(argmin_int(x, x,
                         [&](int i) {
                             seen.insert(i);
                             return 0;
                         }) == x &&
              seen.empty());
    }
    CHECK(argmin_int(-9, 15, [](int x) { return max(0LL, abs(x) - 2); }) == -2);
    stress("selection_inversions", [](mt19937_64& rng) {
        int n = rnd(rng, 1, 55);
        vector<int> a(n + 1);
        for (int& x : a) x = rnd(rng, -8, 8);
        int expected = 0;
        for (int i = 1; i <= n; ++i)
            for (int j = 1; j < i; ++j) expected += a[j] > a[i];
        auto b = a;
        CHECK(count_inversions(b) == expected);
        auto sorted = a;
        sort(sorted.begin() + 1, sorted.end());
        CHECK(sorted == b);
        int l = rnd(rng, 1, n), r = rnd(rng, l, n), k = rnd(rng, 1, r - l + 1);
        sorted = a;
        sort(sorted.begin() + l, sorted.begin() + r + 1);
        CHECK(kth_smallest(a, l, r, k) == sorted[l + k - 1]);
        CHECK(a[l + k - 1] == sorted[l + k - 1]);
        for (int i = l; i <= r; ++i)
            CHECK(i < l + k - 1 ? a[i] <= a[l + k - 1] : a[i] >= a[l + k - 1]);
        CHECK(!kth_smallest(a, l, r, 0));
        CHECK(!kth_smallest(a, l, r, r - l + 2));
        sort(a.begin() + l, a.begin() + r + 1);
        CHECK(a == sorted);
    });

    stress("fractional", [](mt19937_64& rng) {
        int n = rnd(rng, 1, 10), k = rnd(rng, 1, n), len = rnd(rng, 1, 6);
        vector<pair<int, int>> items(n);
        vector<int> x(n + 1), b(n + 1);
        for (int i = 1; i <= n; ++i) {
            items[i - 1] = {rnd(rng, -20, 20), rnd(rng, 1, 10)};
            x[i] = x[i - 1] + rnd(rng, 1, 7);
            b[i] = rnd(rng, 1, 6);
        }
        auto eval = [&](const vector<int>& path) {
            int last = 0, gain = 0;
            long double sum = 0;
            for (int i : path) {
                CHECK(last < i);
                sum += sqrtl(abs(x[i] - x[last] - len));
                gain += b[i];
                last = i;
            }
            CHECK(last == n);
            return sum / gain;
        };
        long double high = -1e9L, low = 1e9L;
        for (u64 s = 1; s < (1ULL << n); ++s) {
            int num = 0, den = 0;
            vector<int> path;
            for (int i = 0; i < n; ++i)
                if (s >> i & 1) {
                    num += items[i].first;
                    den += items[i].second;
                    path.push_back(i + 1);
                }
            if (ssize(path) == k) high = max(high, static_cast<long double>(num) / den);
            if (path.back() == n) low = min(low, eval(path));
        }
        CHECK(abs(max_ratio(items, k) - high) < 1e-12L);
        auto [score, path] = min_ratio_route(x, b, len);
        CHECK(abs(score - low) < 1e-12L && abs(eval(path) - low) < 1e-12L);
    });

    stress("ternary_search", [](mt19937_64& rng) {
        int l = rnd(rng, -150, 50), r = rnd(rng, l, 200), peak = rnd(rng, -220, 220);
        auto f = [&](int x) { return (x - peak) * (x - peak); };
        int best = l;
        for (int i = l; i <= r; ++i)
            if (f(i) < f(best)) best = i;
        CHECK(argmin_int(l, r, f) == best);
        long double c = peak + 0.25L;
        long double arg = argmax_real(l, r, [&](long double x) { return -abs(x - c); });
        CHECK(abs(arg - clamp<long double>(c, l, r)) < 1e-10L);
    });

    stress("subset_count", [](mt19937_64& rng) {
        int n = rnd(rng, 0, 14), limit = rnd(rng, -25, 25);
        vector<int> a(n + 1);
        for (auto& x : a) x = rnd(rng, -10, 10);
        int count = 0;
        for (int s = 0; s < (1LL << n); ++s) {
            int sum = 0;
            for (int i = 1; i <= n; ++i)
                if (s >> (i - 1) & 1) sum += a[i];
            count += sum <= limit;
        }
        CHECK(count_subsets_leq(a, limit) == count);
    });
    stress("intervals", [](mt19937_64& rng) {
        vector<pair<int, int>> v;
        int n = rnd(rng, 0, 24);
        while (n--) {
            int x = rnd(rng, -10, 10);
            v.emplace_back(x, rnd(rng, x, 10));
        }
        auto got = merge_intervals(v);
        for (int i = 1; i < ssize(got); ++i) CHECK(got[i - 1].second < got[i].first);
        // 检查所有整数和半整数点，区分相邻区间与相交区间。
        for (int i = -21; i <= 21; ++i) {
            auto covers = [&](auto p) { return 2 * p.first <= i && i <= 2 * p.second; };
            CHECK(ranges::any_of(got, covers) == ranges::any_of(v, covers));
        }
    });
}
