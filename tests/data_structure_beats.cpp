#include "tests/test.hpp"
#include "algo/data_structure/segment_beats.hpp"
#include "algo/data_structure/winning_cards.hpp"

void test() {
    // 三个维度都很大时不能按第二维上界开数组。
    int limit = 1000000000000LL;
    CHECK(winning_cards(limit, limit, limit, {}) ==
          static_cast<i128>(limit) * limit * limit);
    CHECK(winning_cards(1, LLONG_MAX, 1, {{0, LLONG_MAX, 0}}) == LLONG_MAX);
    CHECK(!winning_cards(4, 0, 2, {{1, 1, 1}}));
    vector<array<int, 3>> small;
    for (int x = 0; x <= 3; ++x)
        for (int y = 0; y <= 3; ++y)
            for (int z = 0; z <= 3; ++z) small.push_back({x, y, z});
    for (auto first : small)
        for (auto second : small) {
            int ans = 0;
            for (int a = 1; a <= 3; ++a)
                for (int b = 1; b <= 3; ++b)
                    for (int c = 1; c <= 3; ++c) {
                        auto win = [&](auto t) {
                            return (a > t[0]) + (b > t[1]) + (c > t[2]) >= 2;
                        };
                        ans += win(first) && win(second);
                    }
            CHECK(winning_cards(3, 3, 3, {first, second}) == ans);
        }
    // 恰好压到次大值时必须递归，以便正确合并最大值组及递减次数。
    SegmentBeats tree({0, 8, 5, 8, 0});
    tree.chmin(1, 4, 5);
    tree.add(1, 4, 10);
    tree.chmax(1, 4, 14);
    tree.chmin(1, 4, 14);
    CHECK(tree.query(1, 4).sum == 56);
    CHECK(tree.query(1, 4).history == 15);
    CHECK(tree.cap_count(1) == 2 && tree.cap_count(2) == 1 && tree.cap_count(4) == 0);
    SegmentBeats wide({0, LLONG_MAX, LLONG_MIN, LLONG_MAX});
    CHECK(wide.query(1, 3).sum == static_cast<i128>(LLONG_MAX) * 2 + LLONG_MIN);
    CHECK(wide.query(1, 3).second_max == LLONG_MIN);
    wide.chmin(1, 3, LLONG_MAX - 1);
    CHECK(wide.query(1, 2).sum == -2);
    CHECK(winning_cards(10000000000LL, 2, 10000000000LL, {}) ==
          static_cast<i128>(20000000000LL) * 10000000000LL);

    stress("segment_beats", [&](mt19937_64& rng) {
        int n = rnd(rng, 1, 40);
        bool initial = rng() & 1;
        record_case(n, initial);
        vector<int> a(n + 1), active(n + 1, initial), caps(n + 1);
        for (int i = 1; i <= n; ++i) a[i] = rnd(rng, -7, 7);
        vector<int> history = a;
        auto t = initial ? SegmentBeats(a) : SegmentBeats(n);
        auto verify = [&](int l, int r) {
            vector<int> values;
            int best = LLONG_MIN;
            for (int i = l; i <= r; ++i)
                if (active[i]) {
                    values.push_back(a[i]);
                    best = max(best, history[i]);
                }
            auto q = t.query(l, r);
            CHECK(q.count == static_cast<int>(values.size()));
            CHECK(q.sum == accumulate(values.begin(), values.end(), 0LL));
            if (!values.empty()) {
                sort(values.begin(), values.end());
                CHECK(q.mx == values.back() && q.mn == values.front());
                CHECK(q.history == best);
                CHECK(q.high_count == count(values.begin(), values.end(), q.mx));
                CHECK(q.low_count == count(values.begin(), values.end(), q.mn));
                if (q.mx != q.mn) {
                    CHECK(q.second_max == values[values.size() - q.high_count - 1]);
                    CHECK(q.second_min == values[q.low_count]);
                }
            }
        };
        for (int t1 = 0; t1 < 200; ++t1) {
            int l = rnd(rng, 1, n), r = rnd(rng, l, n), v = rnd(rng, -30, 30);
            if (rng() % 3 == 0) l = 1, r = n;
            int op = rnd(rng, 0, 11);
            if (op == 0) {
                t.insert(l, v);
                active[l] = 1;
                caps[l] = 0;
                history[l] = a[l] = v;
            } else if (op <= 9) {
                if (op <= 3)
                    t.add(l, r, v);
                else if (op <= 6)
                    t.chmin(l, r, v);
                else
                    t.chmax(l, r, v);
                for (int i = l; i <= r; ++i)
                    if (active[i]) {
                        if (op <= 3)
                            a[i] += v;
                        else if (op <= 6) {
                            caps[i] += a[i] > v;
                            a[i] = min(a[i], v);
                        } else
                            a[i] = max(a[i], v);
                        history[i] = max(history[i], a[i]);
                    }
            } else {
                verify(l, r);
                CHECK(t.cap_count(l) == caps[l]);
            }
            verify(1, n);
        }
        for (int i = 1; i <= n; ++i) {
            verify(i, i);
            CHECK(t.cap_count(i) == caps[i]);
        }
    });

    stress("winning_cards", [&](mt19937_64& rng) {
        int p = rnd(rng, 1, 7), q = rnd(rng, 1, 7), r = rnd(rng, 1, 7);
        int n = rnd(rng, 0, 8);
        record_case(n, p, q, r);
        vector<array<int, 3>> cards(n);
        for (auto& [x, y, z] : cards) {
            x = rnd(rng, -1, p + 1);
            y = rnd(rng, -1, q + 1);
            z = rnd(rng, -1, r + 1);
        }
        record_case(cards);
        int ans = 0;
        for (int a = 1; a <= p; ++a)
            for (int b = 1; b <= q; ++b)
                for (int c = 1; c <= r; ++c) {
                    bool good = true;
                    for (auto [x, y, z] : cards)
                        if ((a > x) + (b > y) + (c > z) < 2) good = false;
                    ans += good;
                }
        CHECK(winning_cards(p, q, r, cards) == ans);
    });
}
