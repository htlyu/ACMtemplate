#include "tests/test.hpp"
#include "algo/graph/min_cost_flow.hpp"
#include "algo/graph/bounded_flow.hpp"
#include "algo/graph/bounded_cost_flow.hpp"

using Edges = vector<array<int, 5>>;

// 枚举每条边的实际流量，对每个源汇流值记录最小费用。
static map<int, i128> enumerate(int n, const Edges& edges,
                                const vector<i128>& prices = {}) {
    map<int, i128> best;
    vector<int> delta(n + 1);
    auto search = [&](auto&& self, int i, i128 cost) -> void {
        if (i == ssize(edges)) {
            for (int u = 2; u < n; ++u)
                if (delta[u]) return;
            int value = delta[1];
            if (!best.contains(value) || best[value] > cost) best[value] = cost;
            return;
        }
        auto [u, v, lo, hi, w] = edges[i];
        for (int x = lo; x <= hi; ++x) {
            delta[u] += x;
            delta[v] -= x;
            self(self, i + 1, cost + x * (prices.empty() ? w : prices[i]));
            delta[u] -= x;
            delta[v] += x;
        }
    };
    search(search, 0, 0);
    return best;
}

static int check_flow(int n, const Edges& edges, const vector<int>& flow, int value) {
    CHECK(flow.size() == edges.size() + 1);
    vector<int> delta(n + 1);
    int cost = 0;
    for (int id = 1; id <= ssize(edges); ++id) {
        auto [u, v, lo, hi, w] = edges[id - 1];
        CHECK(lo <= flow[id] && flow[id] <= hi);
        delta[u] += flow[id];
        delta[v] -= flow[id];
        cost += w * flow[id];
    }
    delta[1] -= value;
    delta[n] += value;
    for (int x : delta) CHECK(!x);
    return cost;
}

static void check_bounds(mt19937_64& rng) {
    int n = rnd(rng, 2, 5), m = rnd(rng, 0, 7);
    record_case(n, m);
    BoundedFlow f(n);
    Edges edges;
    for (int i = 1; i <= m; ++i) {
        int u = rnd(rng, 1, n), v = rnd(rng, 1, n);
        int lo = rnd(rng, 0, 1), hi = rnd(rng, lo, 3);
        edges.push_back({u, v, lo, hi, rnd(rng, -5, 4)});
        record_case(u, v, lo, hi, edges.back()[4]);
        CHECK(f.add_edge(u, v, lo, hi) == i);
    }
    auto best = enumerate(n, edges);
    auto circulation = f.circulation();
    CHECK(circulation.has_value() == best.contains(0));
    if (circulation) check_flow(n, edges, circulation->flow, 0);
    for (bool nonnegative : {false, true}) {
        auto lo = f.min_flow(1, n, nonnegative), hi = f.max_flow(1, n, nonnegative);
        auto first = nonnegative ? best.lower_bound(0LL) : best.begin();
        CHECK(lo.has_value() == (first != best.end()));
        CHECK(hi.has_value() == lo.has_value());
        if (lo) {
            CHECK(lo->value == first->first);
            CHECK(hi->value == best.rbegin()->first);
            check_flow(n, edges, lo->flow, lo->value);
            check_flow(n, edges, hi->flow, hi->value);
        }
    }
    auto min_cost = bounded_cost_flow(n, edges);
    CHECK(min_cost.has_value() == best.contains(0));
    if (min_cost) {
        CHECK(min_cost->first == best[0]);
        CHECK(check_flow(n, edges, min_cost->second, 0) == min_cost->first);
    }
    for (int demand = -3; demand <= 3; ++demand) {
        auto result = bounded_cost_flow(n, edges, 1, n, demand);
        CHECK(result.has_value() == best.contains(demand));
        if (result) {
            CHECK(result->first == best[demand]);
            CHECK(check_flow(n, edges, result->second, demand) == result->first);
        }
    }
}

// 小图边价绝对值至多 18/10，非零最小 1/10，格距至少 2^(-P-3)。
// 用整格计算真实二进制边价。整数零环除以十后可能成为微小负环。
static void check_tenths(int n, Edges edges, int limit) {
    constexpr int bits = LDBL_MANT_DIG + 3;
    vector<i128> prices;
    MinCostFlow<long double> f(n + 2);
    for (auto [u, v, lo, cap, w] : edges) {
        long double x = w / 10.L;
        prices.push_back(ldexp(x, bits));
        CHECK(ldexp((long double)prices.back(), -bits) == x);
        f.add_edge(u, v, cap, x);
    }
    constexpr i128 inf = i128(1) << 125;
    vector<i128> d(n + 1, inf);
    d[1] = 0;
    bool cycle = false;
    for (int r = 1; r <= n; ++r) {
        auto next = d;
        for (int i = 0; i < ssize(edges); ++i) {
            auto [u, v, lo, cap, w] = edges[i];
            if (cap && d[u] != inf) next[v] = min(next[v], d[u] + prices[i]);
        }
        if (r == n) cycle = d != next;
        d.swap(next);
    }
    // 仅最初从源可达的边能被送流。孤立负环不能靠环流降低枚举答案。
    for (auto& e : edges)
        if (d[e[0]] == inf) e[3] = 0;
    auto best = enumerate(n, edges, prices);
    auto expected = enumerate(n, edges);
    for (int fallback : {0, 1}) {
        auto g = f;
        if (fallback) g.add_edge(n + 1, n + 2, 1, ldexp(1.L, LDBL_MAX_EXP - 1));
        int sent = 0;
        i128 paid = 0;
        long double sum = 0;
        for (int q : {limit, LLONG_MAX}) {
            auto got = g.send(1, n, q);
            if (cycle) {
                if (q)
                    CHECK(!got);
                else
                    CHECK(got == pair{0LL, 0.L});
                for (int i = 1; i <= ssize(edges); ++i) CHECK(!g.flow(i));
                if (q) break;
                continue;
            }
            auto [flow, cost] = *prev(best.upper_bound(q));
            CHECK(got && got->first == flow - sent);
            CHECK(got->second == ldexp((long double)(cost - paid), -bits));
            sum += got->second;
            CHECK(abs(sum - expected.at(flow) / 10.L) < 1e-10L);
            vector<int> x(edges.size() + 1);
            i128 actual = 0;
            for (int i = 1; i <= ssize(edges); ++i) {
                x[i] = g.flow(i);
                actual += prices[i - 1] * x[i];
            }
            CHECK(actual == cost);
            CHECK(check_flow(n, edges, x, flow) == expected.at(flow));
            paid = cost;
            sent = flow;
        }
    }
}

static void check_cost(mt19937_64& rng) {
    int n = rnd(rng, 2, 5), m = rnd(rng, 0, 8);
    record_case(n, m);
    Edges edges;
    MinCostFlow<> f(n);
    MinCostFlow<long double> real(n);
    vector<int> potential(n + 1);
    for (int& x : potential) x = rnd(rng, -6, 6);
    for (int i = 1; i <= m; ++i) {
        int u = rnd(rng, 1, n), v = rnd(rng, 1, n), cap = rnd(rng, 0, 2);
        // 允许负边，但保证任意环的费用非负。
        int w = rnd(rng, 0, 6) + potential[u] - potential[v];
        edges.push_back({u, v, 0, cap, w});
        record_case(u, v, cap, w);
        CHECK(f.add_edge(u, v, cap, w) == i);
        CHECK(real.add_edge(u, v, cap, w / 8.L) == i);
    }
    auto best = enumerate(n, edges);
    int limit = rnd(rng, 0, 5);
    record_case("limit", limit);
    check_tenths(n, edges, limit);
    auto [value, cost] = *prev(best.upper_bound(limit));
    auto a = f.send(1, n, limit);
    auto b = real.send(1, n, limit);
    CHECK(a && a->first == value && a->second == cost);
    CHECK(b && b->first == value && b->second == cost / 8.L);
    auto more = f.send(1, n);
    auto extra = real.send(1, n);
    auto [max_flow, total] = *best.rbegin();
    CHECK(more && more->first + value == max_flow && more->second + cost == total);
    CHECK(extra && extra->first + value == max_flow);
    CHECK(extra->second + b->second == total / 8.L);
    vector<int> flow(m + 1);
    for (int i = 1; i <= m; ++i) flow[i] = f.flow(i);
    CHECK(check_flow(n, edges, flow, max_flow) == total);
    for (int i = 1; i <= m; ++i) flow[i] = real.flow(i);
    CHECK(check_flow(n, edges, flow, max_flow) == total);
}

void test() {
    BoundedFlow f(2);
    f.add_edge(2, 1, 3, 6);
    CHECK(f.min_flow(1, 2)->value == -6);
    CHECK(f.max_flow(1, 2)->value == -3);
    CHECK(!f.max_flow(1, 2, true));
    f.add_edge(1, 2, 3, 1);
    CHECK(!f.circulation());
    CHECK(!bounded_cost_flow(2, {{1, 2, 1, 0, 3}}));
    CHECK(bounded_cost_flow(1, {}, 1, 1, 0)->first == 0);
    CHECK(!bounded_cost_flow(1, {}, 1, 1, 1));
    CHECK(!bounded_cost_flow(1, {}, 0, 1, -1));
    MinCostFlow<> g(2);
    g.add_edge(1, 2, 1, -1);
    g.add_edge(2, 1, 1, -1);
    CHECK(!g.send(1, 2));
    MinCostFlow<> wide(2);
    wide.add_edge(1, 2, LLONG_MAX, LLONG_MIN);
    CHECK(wide.send(1, 2)->second == static_cast<i128>(LLONG_MAX) * LLONG_MIN);
    CHECK(bounded_cost_flow(1, {{1, 1, 0, 2, LLONG_MIN}})->first ==
          static_cast<i128>(2) * LLONG_MIN);
    // 对 53、64、113 位浮点数，两种符号里必有一种出现可达负环。
    for (int sign : {-1, 1})
        check_tenths(
            3, {{1, 2, 0, 1, sign}, {2, 3, 0, 1, 2 * sign}, {3, 1, 0, 1, -3 * sign}}, 1);
    // GROUP=graph_cost ROUNDS=1 SEED=20275709，零上限之后继续求流。
    check_tenths(3,
                 {{1, 3, 0, 2, 4},
                  {3, 2, 0, 2, 2},
                  {2, 1, 0, 0, 0},
                  {1, 2, 0, 1, 11},
                  {2, 1, 0, 2, -6},
                  {2, 3, 0, 0, 0}},
                 0);
    stress("graph_bounds", check_bounds);
    stress("graph_cost", check_cost);
}
