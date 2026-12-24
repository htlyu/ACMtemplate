#include "tests/test.hpp"
#include "algo/data_structure/frequency_forest.hpp"

template <bool persistent> void check_forest(mt19937_64& rng, bool with_sum) {
    int n = rnd(rng, 1, 25), groups = rnd(rng, 2, 5);
    record_case(n, groups, with_sum);
    FrequencyForest<persistent> f(n, with_sum);
    vector<int> roots(groups);
    vector<vector<int>> a(groups, vector<int>(n + 1));

    auto verify = [&](int root, const vector<int>& counts) {
        int top = *max_element(counts.begin(), counts.end());
        int sum = 0, last = 0;
        for (int x = 1; x <= n; ++x)
            if (counts[x] == top && top > 0) sum += x, last = x;
        CHECK(f.total(root) == accumulate(counts.begin(), counts.end(), 0LL));
        if (with_sum) CHECK(f.mode(root) == pair<int, int>(top, sum));
        CHECK(f.mode_key(root) == last);
        vector<int> seen(n + 1);
        f.for_each(root, [&](int x, int c) {
            CHECK(!seen[x] && c > 0);
            seen[x] = c;
        });
        CHECK(seen == counts);
        int l = rnd(rng, 1, n), r = rnd(rng, l, n);
        int cnt = 0, mx = 0, first = 0;
        for (int x = l; x <= r; ++x) {
            cnt += counts[x];
            if (counts[x] > mx) mx = counts[x], first = x;
        }
        CHECK(f.query(root, l, r) == array<int, 3>{cnt, mx, first});
    };

    vector<pair<int, vector<int>>> history;
    for (int t = 0; t < 80; ++t) {
        int i = rnd(rng, 0, groups - 1), j = (i + rnd(rng, 1, groups - 1)) % groups;
        int op = rnd(rng, 0, 4);
        if constexpr (persistent) history.emplace_back(roots[i], a[i]);
        if (op < 3) {
            int x = rnd(rng, 1, n), d = rnd(rng, -a[i][x], 5);
            roots[i] = f.add(roots[i], x, d);
            a[i][x] += d;
        } else {
            int l = op == 3 ? rnd(rng, 1, n) : 1;
            int r = op == 3 ? rnd(rng, l, n) : n;
            int moved = roots[i];
            if (op == 3)
                tie(roots[i], moved) = f.split(roots[i], l, r);
            else
                roots[i] = 0;
            if constexpr (persistent) history.emplace_back(roots[j], a[j]);
            roots[j] = f.merge(roots[j], moved);
            for (int x = l; x <= r; ++x) a[j][x] += exchange(a[i][x], 0);
        }
        verify(roots[i], a[i]);
        verify(roots[j], a[j]);
        if constexpr (persistent) {
            auto& [root, old] = history[rnd(rng, 0, history.size() - 1)];
            verify(root, old);
        }
    }
    for (auto& [root, old] : history) verify(root, old);
}

void test() {
    FrequencyForest<true> f(3);
    int p = f.add(0, 2, 7), q = f.merge(p, p);
    CHECK(f.total(p) == 7 && f.total(q) == 14);
    CHECK(f.query(p, 1, 1) == array<int, 3>{0, 0, 0});
    int v = f.add(0, 1, INT32_MAX);
    bool caught = false;
    try {
        f.merge(p, v);
    } catch (const overflow_error&) {
        caught = true;
    }
    CHECK(caught);

    stress("frequency_destructive",
           [&](mt19937_64& rng) { check_forest<false>(rng, true); });
    stress("frequency_persistent",
           [&](mt19937_64& rng) { check_forest<true>(rng, true); });
    stress("frequency_compact", [&](mt19937_64& rng) { check_forest<true>(rng, false); });
}
