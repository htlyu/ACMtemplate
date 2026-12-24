#include "tests/test.hpp"
#include "algo/graph/bipartite_cover.hpp"
#include "algo/graph/vertex_cut.hpp"
#include "algo/graph/cut_components.hpp"
#include "algo/graph/min_cut.hpp"
using Edges = vector<array<int, 2>>;
constexpr int H = LLONG_MAX;
static void cover_test(mt19937_64& rng) {
    int n = rnd(rng, 0, 6), m = rnd(rng, 0, 6);
    Edges e;
    if (n && m)
        for (int i = rnd(rng, 0, 25); i; --i)
            e.push_back({rnd(rng, 1, n), rnd(rng, 1, m)});
    record_case(n, m, e);
    int best = H, must = 0, may = 0;
    for (int s = 0; s < 1LL << (n + m); ++s) {
        bool ok = true;
        for (auto [u, v] : e)
            if (!(s >> (u - 1) & 1) && !(s >> (v + n - 1) & 1)) {
                ok = false;
                break;
            }
        if (!ok) continue;
        int k = popcount(u64(s));
        if (k < best)
            best = k, must = may = s;
        else if (k == best)
            must &= s, may |= s;
    }
    auto run = [&]<class C>() {
        C f(n, m, e);
        CHECK(f.size == best);
        // 固定一组最大匹配时，每个最小点覆盖在每条匹配边上恰取一个端点。
        // 并集是所有必匹配点，规范覆盖在左侧取并集、右侧取交集。
        for (int i = 1; i <= n; ++i)
            CHECK(f.left[i] == (may >> (i - 1) & 1) && f.required_left[i] == f.left[i]);
        for (int i = 1; i <= m; ++i)
            CHECK(f.right[i] == (must >> (n + i - 1) & 1) &&
                  f.required_right[i] == (may >> (n + i - 1) & 1));
    };
    run.template operator()<BipartiteCover>();
}
static void separator(mt19937_64& rng) {
    int n = rnd(rng, 1, 8);
    auto node = [&]() { return rnd(rng, 1, n); };
    int s = node(), t = node();
    Edges e(rng() % 22);
    for (auto& [u, v] : e) u = node(), v = node();
    vector<int> w(n + 1);
    bool small = rng() % 2;
    for (int i = 1; i <= n; ++i)
        w[i] = !small && rng() % 3 == 0 ? H - int64_t(rng() % 3) : rng() % 11;
    record_case(w, e, s, t);
    const i128 inf = i128(1) << 100;
    for (bool allow : {false, true}) {
        auto value = [&](int mask) -> i128 {
            auto gone = [&](int x) { return mask >> x & 1; };
            if (!allow && (gone(s) || gone(t))) return inf;
            int seen = gone(s) ? 0 : 1LL << s;
            for (int k = 0; k < n; ++k)
                for (auto [u, v] : e) {
                    int b = (1LL << u) | (1LL << v);
                    if ((seen & b) && !(mask & b)) seen |= b;
                }
            if (seen >> t & 1) return inf;
            i128 sum = 0;
            for (int i = 1; i <= n; ++i)
                if (gone(i)) sum += w[i];
            return sum;
        };
        i128 best = inf;
        for (int i = 0; i < 1LL << n; ++i) best = min(best, value(2 * i));
        auto run = [&](auto solve) {
            try {
                auto ans = solve(w, e, s, t, allow);
                CHECK(bool(ans) == (best != inf));
                if (!ans) return;
                CHECK(ans->first == best);
                int removed = 0;
                for (int x : ans->second) {
                    CHECK(x > 0 && x <= n && !(removed >> x & 1));
                    removed |= 1LL << x;
                }
                CHECK(value(removed) == best);
            } catch (const overflow_error&) {
                CHECK(H < best && best < inf);
            }
        };
        run(vertex_cut);
    }
}
static void cut_classification(mt19937_64& rng) {
    int n = rnd(rng, 2, 8), m = rnd(rng, 0, 26);
    auto node = [&]() { return rnd(rng, 1, n); };
    int s = node(), t = node();
    if (s == t) t = t % n + 1;
    Dinic f(n);
    vector<array<int, 3>> e;
    for (int i = 0; i < m; ++i) {
        int u = node(), v = node(), cap = rng() % 3 ? 0 : rng() % 12;
        if (rng() % 9 == 0) cap = H;
        e.push_back({u, v, cap});
        f.add_edge(u, v, cap);
    }
    record_case(n, e, s, t);
    i128 best = i128(1) << 100;
    u64 must = 0, may = 0, side_and = 0, side_or = 0;
    for (int side = 0; side < 1LL << n; ++side) {
        auto in = [&](int x) { return side >> (x - 1) & 1; };
        if (!in(s) || in(t)) continue;
        i128 val = 0;
        u64 subset = 0;
        for (int i = 0; i < m; ++i) {
            auto [u, v, w] = e[i];
            if (in(u) && !in(v)) val += w, subset |= 1ULL << i;
        }
        if (val < best)
            side_and = side_or = side;
        else if (val == best)
            side_and &= side, side_or |= side;
        if (val < best)
            best = val, must = may = subset;
        else if (val == best)
            must &= subset, may |= subset;
    }
    i128 sent = 0;
    while (int z = f.max_flow(s, t)) sent += z;
    CHECK(sent == best);
    auto [k, id] = cut_components(f, s, t);
    CHECK(id[s] == 1 && id[t] == k && k >= 2);
    for (int u = 1; u <= n; ++u) {
        CHECK((id[u] == 1) == bool(side_and >> (u - 1) & 1));
        CHECK((id[u] == k) == !(side_or >> (u - 1) & 1));
    }
    auto run = [&](auto solve) {
        auto ans = solve(f, s, t);
        CHECK(ssize(ans) == m + 1);
        for (int i = 0; i < m; ++i)
            CHECK(ans[i + 1].possible == (may >> i & 1) &&
                  ans[i + 1].required == (must >> i & 1));
    };
    run(cut_edges);
}
void test() {
    stress("alternating_cover", cover_test);
    stress("vertex_separator_wide", separator);
    stress("minimum_cut_zero", cut_classification);
}
