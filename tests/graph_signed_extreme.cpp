#include "tests/test.hpp"
#include "algo/graph/checked_distances.hpp"
#include "algo/graph/spfa.hpp"
#include "algo/graph/weighted_graph.hpp"
#include "algo/graph/signed_paths.hpp"
#include "algo/graph/residue_paths.hpp"

using Arcs = vector<array<int, 3>>;
constexpr i128 unreachable = i128(1) << 120;
static void check_signed(int n, const Arcs& e) {
    record_case(n, e);
    auto g = weighted_graph(n, e);
    vector<vector<i128>> d(n + 1, vector<i128>(n + 1, unreachable));
    for (int u = 0; u <= n; ++u) d[0][u] = d[u][u] = 0;
    for (auto [u, v, w] : e) d[u][v] = min<i128>(d[u][v], w);
    for (int k = 1; k <= n; ++k)
        for (int u = 0; u <= n; ++u)
            if (d[u][k] != unreachable)
                for (int v = 1; v <= n; ++v)
                    if (d[k][v] != unreachable) d[u][v] = min(d[u][v], d[u][k] + d[k][v]);
    for (int s = 0; s <= n; ++s) {
        bool negative = false, too_big = false;
        vector<int> expected(n + 1, graph_inf);
        for (int v = 1; v <= n; ++v)
            if (d[s][v] != unreachable) {
                negative |= d[v][v] < 0;
                if (d[s][v] >= graph_inf || d[s][v] < LLONG_MIN)
                    too_big = true;
                else
                    expected[v] = d[s][v];
            }
        auto check = [&](auto fn) {
            try {
                auto got = fn();
                CHECK(!got == negative);
                if (got) CHECK(!too_big && *got == expected);
            } catch (const overflow_error&) {
                CHECK(too_big && !negative);
            }
        };
        check([&] { return bellman_ford(n, e, s); });
        check([&] { return spfa(g, s); });
    }
}
static void check_residue(const vector<int>& a) {
    record_case(a);
    int q = 0;
    for (int x : a)
        if (x > 0 && (!q || q > x)) q = x;
    vector<i128> d(q, unreachable);
    if (q) d[0] = 0;
    // 最小值对应简单路，独立地限制至多 q−1 次加入面值。
    for (int k = 1; k < q; ++k) {
        auto old = d;
        for (int r = 0; r < q; ++r)
            for (int x : a) {
                int j = ((i128)x + r) % q;
                d[j] = min(d[j], old[r] + x);
            }
        if (d == old) break;
    }
    auto prefix = [&](i128 x) {
        if (!q) return i128(x >= 0);
        i128 count = 0;
        for (i128 v : d)
            if (x >= v) count += (x - v) / q + 1;
        return count;
    };
    static const vector<int> endpoints = {LLONG_MIN,     -1,       0, 1, 2, 7, 19, 20, 80,
                                          LLONG_MAX - 1, LLONG_MAX};
    auto check = [&](const ResiduePaths& p) {
        for (int i = 0; i < q; ++i) {
            i128 x = p.minimum(i);
            CHECK(min(x, unreachable) == d[i]);
        }
        for (int l : endpoints)
            for (int r : endpoints) {
                i128 expected = l <= r ? prefix(r) - prefix(i128(l) - 1) : 0;
                CHECK(p.count(l, r) == expected);
            }
    };
    check(ResiduePaths(a));
}
template <class R> void high_scale() {
    R large({0, LLONG_MAX});
    CHECK(large.count(LLONG_MIN, LLONG_MAX) == 2);
    CHECK(large.count(LLONG_MAX - 1, LLONG_MAX) == 1);
    CHECK(large.count(1, LLONG_MAX - 1) == 0);
    int g = LLONG_MAX / 3;
    R p({3 * g, 2 * g, 0});
    CHECK(p.minimum(g) == i128(3) * g);
    CHECK(p.minimum(g + 1) >= unreachable);
    CHECK(p.count(-1, LLONG_MAX) == 3);
    CHECK(p.count(2 * g, 3 * g - 1) == 1);
}
void test() {
    // 可达负环每轮仅改善一次。超过 65534 轮不能把新标签当成未到达。
    for (int n : {65534, 65535, 65536, 131111}) {
        vector<array<int, 3>> e = {{2, 2, -1}};
        CHECK(!bellman_ford(n, e, 2));
        CHECK(!bellman_ford(n, e, 0));
        auto d = bellman_ford(n, e, 1);
        CHECK(d && (*d)[2] == LLONG_MAX);
    }
    CHECK(spfa({}, 0) == optional<vector<int>>(vector<int>{}));
    check_signed(0, {});
    check_signed(5,
                 {{1, 2, 0}, {1, 3, 0}, {2, 4, 10}, {3, 4, -10}, {3, 2, -1}, {4, 5, 1}});
    check_signed(3, {{1, 2, -1}, {1, 3, -2}, {3, 2, -1}});
    for (int m : {3, 7, 16}) {
        for (int d : {m, m + 1})
            for (int off : {-1, 0, 1})
                for (int sign : {-1, 1}) {
                    Arcs cycle;
                    for (int i = 1; i <= m; i++)
                        cycle.push_back(
                            {i, i % m + 1, sign * ((LLONG_MAX - 1) / d + off)});
                    check_signed(m, cycle);
                }
    }
    {
        int n = 150000;
        Arcs e;
        for (int i = 1; i < 300; ++i) e.push_back({i, i + 1, -1});
        for (int i = n - 1; i >= 300; --i) e.push_back({i, i + 1, -1});
        auto d = bellman_ford(n, e, 1);
        CHECK(d && (*d)[n] == 1 - n);
        CHECK(spfa(weighted_graph(n, e), 1) == d);
        e.clear();
        for (int k = 1; k <= 2; ++k)
            for (int i = k; i < 1250; i += 2) e.push_back({i, i + 1, -1});
        CHECK(bellman_ford(1250, e, 1)->back() == -1249);
    }
    check_signed(1, {{1, 1, LLONG_MIN}});
    check_signed(4, {{1, 2, LLONG_MAX}, {2, 3, LLONG_MIN}, {3, 2, 0}, {1, 4, LLONG_MAX}});
    check_signed(
        5, {{1, 2, LLONG_MAX}, {1, 3, 0}, {3, 2, -2}, {2, 4, LLONG_MIN + 2}, {4, 5, 1}});
    check_signed(4, {{1, 2, LLONG_MIN}, {2, 3, -1}, {3, 4, LLONG_MAX}});
    check_signed(5, {{1, 2, 3}, {1, 3, 8}, {3, 2, -8}, {2, 4, 5}, {4, 3, 3}, {3, 5, 1}});
    check_residue({});
    check_residue({0, 0});
    check_residue({1, LLONG_MAX});
    check_residue({10, 31, 16});
    check_residue({6, 10, 15});
    check_residue({6, 9, 10});
    check_residue({9, 8, LLONG_MAX, LLONG_MAX - 1, 0, 17});
    check_residue({14, LLONG_MAX - 2, LLONG_MAX, 28});
    high_scale<ResiduePaths>();
    check_residue({6, 11, 8});
    CHECK(ResiduePaths({6, 11, 8}).minimum(3) == 27);
    int digits = 4, total = 1;
    for (int i = 0; i < 9; ++i) total *= digits;
    for (int mask = 0; mask < total; ++mask) {
        int x = mask;
        Arcs e;
        for (int u = 1; u <= 3; ++u)
            for (int v = 1; v <= 3; ++v, x /= digits)
                if (x % digits) e.push_back({u, v, x % digits - 2});
        testing::details.str("");
        check_signed(3, e);
    }

    int combos = 0;
    auto walk = [&](auto&& self, vector<int> a, int start) -> void {
        testing::details.str("");
        check_residue(a);
        ranges::reverse(a);
        check_residue(a);
        ++combos;
        if (ssize(a) == 6) return;
        for (int i = start; i <= 9; ++i) {
            auto b = a;
            b.push_back(i);
            self(self, move(b), i);
        }
    };
    walk(walk, {}, 0);
    CHECK(2 * combos == 16016);

    stress("signed_boundaries", [](mt19937_64& rng) {
        int n = rnd(rng, 1, 8), m = rnd(rng, 0, 26);
        Arcs e;
        for (int i = 0; i < m; ++i) {
            int u = rnd(rng, 1, n), v = rnd(rng, 1, n), w = rnd(rng, -5, 8);
            if (rng() % 7 == 0)
                w = LLONG_MIN + (int)(rng() % 7);
            else if (rng() % 8 == 0)
                w = LLONG_MAX - rng() % 7;
            e.push_back({u, v, w});
        }
        check_signed(n, e);
    });
    stress("residue_boundaries", [](mt19937_64& rng) {
        int q = rnd(rng, 1, 25);
        vector<int> a{q};
        for (int n = rnd(rng, 0, 14); n; --n) {
            int x = rnd(rng, q, 150);
            if (rng() % 3 == 0) x = LLONG_MAX - rng() % 100;
            if (rng() % 5 == 0) x = 0;
            a.push_back(x);
        }
        shuffle(a.begin(), a.end(), rng);
        check_residue(a);
    });
}
