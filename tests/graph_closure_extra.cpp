#include "tests/test.hpp"
#include "algo/graph/profit_cut.hpp"
#include "algo/graph/closure.hpp"
#include "algo/graph/densest_subgraph.hpp"
#include "algo/graph/antichain.hpp"
using Pairs = vector<array<int, 2>>;
constexpr int H = LLONG_MAX, L = LLONG_MIN;
static int check_set(int n, const vector<int>& chosen) {
    int mask = 0;
    for (int u : chosen) {
        CHECK(1 <= u && u <= n && !(mask >> u & 1));
        mask |= 1LL << u;
    }
    return mask;
}
static void gains(mt19937_64& rng) {
    int n = rnd(rng, 0, 10), m = n ? rnd(rng, 0, 3 * n) : 0;
    vector<int> w(n + 1);
    int budget = H;
    for (int i = 1; i <= n; ++i) {
        int choices[] = {L, -H, -1, 0, 0, 1, budget, budget / 2, int64_t(rng() % 23) - 8};
        w[i] = min<int>(choices[rng() % 9], budget);
        if (w[i] > 0) budget -= w[i];
    }
    Pairs e;
    for (int i = 0; i < m; ++i) {
        int u = rnd(rng, 1, n), v = rnd(rng, 1, n);
        e.push_back({u, v});
        if (rng() % 5 == 0) e.push_back({u, v});
    }
    record_case(n, w, e);
    i128 value = 0;
    int minimal = 0, p = 0, q = 1;
    vector<int> count(2LL << n);
    for (int s = 0; s < (1LL << n); ++s) {
        int z = s << 1;
        i128 gain = 0;
        for (int i = 1; i <= n; ++i)
            if (z >> i & 1) gain += w[i];
        bool ok = true;
        for (auto [u, v] : e)
            if (z >> u & 1) {
                if (!(z >> v & 1))
                    ok = false;
                else
                    ++count[z];
            }
        int size = popcount(u64(s));
        if (count[z] * q > p * size) p = count[z], q = size;
        if (!ok) continue;
        if (gain > value)
            value = gain, minimal = z;
        else if (gain == value)
            minimal &= z;
    }
    auto score = [&](auto solve) {
        auto [v, ans] = solve(w, e);
        CHECK(v == value);
        int mask = check_set(n, ans);
        CHECK(mask == minimal);
    };
    auto density = [&](auto solve) {
        auto ans = solve(n, e);
        int mask = check_set(n, ans);
        CHECK(ans.empty() == !n);
        CHECK(count[mask] * q == p * ssize(ans));
    };
    score(maximum_closure);
    density(densest_subgraph);
}
static void antichains(mt19937_64& rng) {
    int n = rnd(rng, 0, 11);
    vector<int> a(n + 1), r(n + 1);
    iota(a.begin(), a.end(), 0);
    shuffle(a.begin() + 1, a.end(), rng);
    Pairs e;
    int density = rng() % 8;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j < i; ++j)
            if (int64_t(rng() % 8) < density) {
                int u = a[j], v = a[i];
                e.push_back({u, v});
                if (rng() % 3 == 0) e.push_back({u, v});
                r[u] |= 1LL << v;
            }
    shuffle(e.begin(), e.end(), rng);
    record_case(n, e);
    for (int k = 1; k <= n; ++k)
        for (int i = 1; i <= n; ++i)
            if (r[i] >> k & 1) r[i] |= r[k];
    auto valid = [&](int s) {
        for (int u = 1; u <= n; ++u)
            if ((s >> u & 1) && (s & r[u])) return false;
        return true;
    };
    int width = 0, possible = 0;
    for (int i = 0; i < (1LL << n); ++i)
        if (valid(i << 1)) {
            int z = popcount(u64(i));
            if (z > width) width = z, possible = 0;
            if (z == width) possible |= i << 1;
        }
    auto check = [&]<class T>() {
        T t(n, e);
        CHECK(t.width == width && ssize(t.chosen) == n + 1 && ssize(t.possible) == n + 1);
        int selected = 0, seen = 0;
        for (int i = 1; i <= n; ++i) {
            if (t.chosen[i]) selected |= 1LL << i;
            if (t.possible[i]) seen |= 1LL << i;
        }
        CHECK(valid(selected) && popcount(u64(selected)) == width && seen == possible);
    };
    check.template operator()<Antichain>();
}
static void penalties(mt19937_64& rng) {
    int n = rnd(rng, 0, 9), m = n ? rnd(rng, 0, 22) : 0;
    ProfitCut f(n, m);
    vector<i128> w(n + 1);
    vector<array<int, 3>> e;
    for (int i = 1; i <= n; ++i) {
        int x = rnd(rng, -10, 10);
        record_case(i, x);
        w[i] = f.x[i] = rng() % 4 ? i128(x) : i128(x) * H;
    }
    for (int i = 0; i < m; ++i) {
        int u = rnd(rng, 1, n), v = rnd(rng, 1, n);
        int c = rng() % 4 ? rnd(rng, 0, 25) : H;
        e.push_back({u, v, c});
        record_case(u, v, c);
        f.add(u, v, c);
        if (i == m / 2) f.cut();
    }
    i128 best = 0;
    int common = 0;
    auto side = f.cut();
    CHECK(side == f.cut());
    for (int a = 0; a < 1LL << n; ++a) {
        auto take = [&](int u) { return a >> (u - 1) & 1; };
        i128 value = 0, certificate = 0;
        for (int i = 1; i <= n; ++i)
            if (take(i)) value += w[i], certificate += f.x[i];
        for (auto [u, v, c] : e)
            if (take(u) && !take(v)) value -= c;
        for (int i = 2; i < ssize(f.e); ++i)
            if (take(f.e[i ^ 1].to) && !take(f.e[i].to)) certificate -= f.e[i].c;
        CHECK(certificate == value);
        if (value > best)
            best = value, common = a;
        else if (value == best)
            common &= a;
    }
    for (int i = 1; i <= n; ++i) CHECK(side[i] == (common >> (i - 1) & 1));
    i128 potential = 0;
    for (i128 x : f.x)
        if (x > 0) potential += x;
    CHECK(potential == best);
}

void test() {
    for (auto [n, m] : Pairs{{H, 0}, {0, H}, {-1, 1}, {1, -1}}) {
        try {
            ProfitCut cut(n, m);
            CHECK(false);
        } catch (const length_error&) {
        }
    }
    ProfitCut back(4, 3);
    back.x = {0, 1, 1, -1, -1};
    back.add(1, 3, 1);
    back.add(1, 4, 1);
    back.add(2, 3, 1);
    // 先用满 1→3，只剩 2→3→1→4 可以继续抵消。
    CHECK(back.cut() == vector<char>(5));
    CHECK(back.x == vector<i128>(5));
    // 多轮重分层后换向。零增益块全取与不取同价，交集只含孤立正点。
    constexpr int k = 64;
    ProfitCut chain(2 * k + 3, k * (k + 1));
    chain.x[1] = k * k;
    chain.x[2 * k + 2] = 1;
    for (int j = 1; j <= k; j++) chain.x[k + 1 + j] = -k;
    for (int i = 1; i <= k; i++) {
        chain.add(i, i + 1, k * k);
        for (int j = 1; j <= k; j++) chain.add(i + 1, k + 1 + j, 1);
    }
    vector<char> keep(2 * k + 4);
    keep[2 * k + 2] = 1;
    CHECK(chain.cut() == keep);
    CHECK(chain.cut() == keep);
    chain.x[2 * k + 3] = -3;
    chain.add(2 * k + 2, 2 * k + 3, 1);
    CHECK(chain.cut() == vector<char>(2 * k + 4));
    stress("graph_penalties", penalties);
    Antichain via(5, {{1, 3}, {2, 3}, {3, 4}, {3, 5}});
    CHECK(via.width == 2 && !via.possible[3]);
    CHECK(densest_subgraph(2, {{1, 2}}).size() == 2);
    CHECK(densest_subgraph(5, {{1, 2}, {3, 4}, {4, 5}}) == vector<int>({3, 4, 5}));
    CHECK(densest_subgraph(3, {{1, 1}, {1, 1}, {1, 2}, {2, 3}}) == vector<int>({1}));
    CHECK(maximum_closure({}, {}).first == 0);
    CHECK(maximum_closure({0, H, L}, {{1, 2}}).first == 0);
    CHECK(maximum_closure({0, H, -H + 1}, {{1, 2}}).first == 1);
    CHECK(densest_subgraph(0, {}).empty());
    stress("graph_closure_extreme", gains);
    stress("graph_antichain_union", antichains);
}
