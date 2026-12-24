#include "tests/test.hpp"
#include "algo/graph/vertex_cut.hpp"
#include "algo/graph/densest_subgraph.hpp"
#include "algo/graph/dinic.hpp"
#include "algo/graph/closure.hpp"
#include "algo/graph/flow_rollback.hpp"
#include "algo/graph/min_cut.hpp"

using Edges = vector<array<int, 3>>;

static pair<int, vector<int>> all_cuts(int n, const Edges& edges, int s, int t) {
    int best = LLONG_MAX;
    vector<int> masks;
    for (int mask = 0; mask < (1LL << n); ++mask) {
        if (!(mask >> (s - 1) & 1) || (mask >> (t - 1) & 1)) continue;
        int value = 0;
        for (auto [u, v, w] : edges)
            if ((mask >> (u - 1) & 1) && !(mask >> (v - 1) & 1)) value += w;
        if (value < best) {
            best = value;
            masks.clear();
        }
        if (value == best) masks.push_back(mask);
    }
    return {best, masks};
}

static void check_solution(const Dinic& f, const Edges& edges, int s, int t, int value) {
    vector<int> balance(f.n + 1);
    CHECK(f.edge_count() == ssize(edges));
    for (int i = 1; i <= f.edge_count(); ++i) {
        auto [u, v, cap, flow] = f.edge(i);
        CHECK((array<int, 3>{u, v, cap} == edges[i - 1]));
        CHECK(flow >= 0 && flow <= cap);
        balance[u] += flow;
        balance[v] -= flow;
    }
    balance[s] -= value;
    balance[t] += value;
    for (int b : balance) CHECK(b == 0);
}

static void check_flow(mt19937_64& rng) {
    int n = rnd(rng, 2, 7), m = rnd(rng, 0, 16);
    int s = rnd(rng, 1, n), t = s % n + 1;
    record_case(n, m, s, t);
    Dinic f(n);
    Edges edges;
    for (int i = 1; i <= m; ++i) {
        int u = rnd(rng, 1, n), v = rnd(rng, 1, n), w = rnd(rng, 0, 8);
        edges.push_back({u, v, w});
        record_case(u, v, w);
        CHECK(f.add_edge(u, v, w) == i);
    }
    auto [value, cuts] = all_cuts(n, edges, s, t);
    int limit = rnd(rng, 0, 6);
    record_case("limit", limit);
    int sent = f.max_flow(s, t, limit);
    CHECK(sent == min(value, limit));
    check_solution(f, edges, s, t, sent);
    CHECK(f.max_flow(s, t) == value - sent && f.max_flow(s, t) == 0);
    check_solution(f, edges, s, t, value);
    auto side = f.min_cut(s);
    int mask = 0;
    for (int i = 1; i <= n; ++i)
        if (side[i]) mask |= 1LL << (i - 1);
    CHECK(find(cuts.begin(), cuts.end(), mask) != cuts.end());
    auto result = cut_edges(f, s, t);
    for (int id = 1; id <= m; ++id) {
        auto [u, v, cap] = edges[id - 1];
        int count = 0;
        for (int part : cuts) count += (part >> (u - 1) & 1) && !(part >> (v - 1) & 1);
        CHECK(result[id].possible == (count > 0));
        CHECK(result[id].required == (count == ssize(cuts)));
    }

    vector<int> order(m);
    iota(order.begin(), order.end(), 1LL);
    shuffle(order.begin(), order.end(), rng);
    for (int id : order) {
        record_case("remove", id);
        int loss = remove_flow_edge(f, s, t, id);
        CHECK(0 <= loss && loss <= edges[id - 1][2]);
        value -= loss;
        edges[id - 1][2] = 0;
        CHECK(value == all_cuts(n, edges, s, t).first);
        check_solution(f, edges, s, t, value);
    }
}

static void check_vertex_cut(mt19937_64& rng) {
    int n = rnd(rng, 2, 7), s = 1, t = n;
    vector<int> w(n + 1);
    for (int i = 1; i <= n; ++i) w[i] = rnd(rng, 0, 10);
    vector<array<int, 2>> edges(rnd(rng, 0, 15));
    for (auto& [u, v] : edges) {
        u = rnd(rng, 1, n);
        v = rnd(rng, 1, n);
    }
    record_case(n, edges.size(), s, t);
    for (int u = 1; u <= n; ++u) record_case("weight", u, w[u]);
    for (auto [u, v] : edges) record_case(u, v);
    for (bool allow : {false, true}) {
        auto evaluate = [&](int removed) {
            auto gone = [&](int x) { return removed >> (x - 1) & 1; };
            if (!allow && (gone(s) || gone(t))) return LLONG_MAX;
            vector<char> reached(n + 1);
            reached[s] = !gone(s);
            for (int i = 1; i < n; ++i)
                for (auto [u, v] : edges)
                    if (!gone(u) && !gone(v))
                        reached[u] = reached[v] = reached[u] || reached[v];
            if (reached[t]) return LLONG_MAX;
            int cost = 0;
            for (int u = 1; u <= n; ++u)
                if (gone(u)) cost += w[u];
            return cost;
        };
        int best = LLONG_MAX;
        for (int mask = 0; mask < (1LL << n); ++mask) best = min(best, evaluate(mask));
        auto result = vertex_cut(w, edges, s, t, allow);
        CHECK(!result == (best == LLONG_MAX));
        if (!result) continue;
        int actual = 0;
        for (int u : result->second) actual |= 1LL << (u - 1);
        CHECK(evaluate(actual) == best && result->first == best);
    }
}

static void check_closure(mt19937_64& rng) {
    int n = rnd(rng, 1, 8);
    vector<int> w(n + 1);
    for (int i = 1; i <= n; ++i) w[i] = rnd(rng, -9, 9);
    vector<array<int, 2>> edges(rnd(rng, 0, 14));
    for (auto& [u, v] : edges) {
        u = rnd(rng, 1, n);
        v = rnd(rng, 1, n);
    }
    record_case(n, edges.size());
    for (int u = 1; u <= n; ++u) record_case("weight", u, w[u]);
    for (auto [u, v] : edges) record_case(u, v);
    auto mask_of = [](const vector<int>& nodes) {
        int mask = 0;
        for (int u : nodes) mask |= 1LL << (u - 1);
        return mask;
    };
    auto score = [&](int mask) {
        int total = 0, inside = 0;
        bool valid = true;
        auto chosen = [&](int u) { return mask >> (u - 1) & 1; };
        for (int u = 1; u <= n; ++u)
            if (chosen(u)) total += w[u];
        for (auto [u, v] : edges) {
            if (chosen(u) && !chosen(v)) valid = false;
            inside += chosen(u) && chosen(v);
        }
        return pair{valid ? total : LLONG_MIN, inside};
    };
    auto [value, set] = maximum_closure(w, edges);
    auto dense = densest_subgraph(n, edges);
    CHECK(value == score(mask_of(set)).first);
    CHECK(!dense.empty());
    int inside = score(mask_of(dense)).second;
    for (int mask = 0; mask < (1LL << n); ++mask) {
        auto [gain, count] = score(mask);
        CHECK(gain <= value);
        CHECK(count * ssize(dense) <= inside * popcount(static_cast<u64>(mask)));
    }
}

void prior_reverse_flow() {
    Dinic t(4);
    t.add_edge(1, 2, 2);
    int old = t.add_edge(3, 2, 2);
    t.add_edge(2, 4, 1);
    CHECK(t.max_flow(3, 2, 1) == 1);
    CHECK(t.max_flow(1, 4, 2) == 1);
    CHECK(t.edge(old).flow == 1);
}

void test() {
    prior_reverse_flow();
    CHECK(!vertex_cut({0, 7}, {}, 1, 1));
    CHECK(vertex_cut({0, 7}, {}, 1, 1, true) == pair{7LL, vector<int>{1}});
    {
        Dinic f(4);
        f.add_edge(1, 2, 3);
        f.add_edge(2, 2, 8);
        f.add_edge(2, 3, 2);
        f.add_edge(2, 4, 1);
        f.add_edge(3, 4, 4);
        f.add_edge(1, 3, 2);
        CHECK(f.max_flow(1, 4) == 5);
        CHECK(f.edge(2).flow == 0);
        CHECK(remove_flow_edge(f, 1, 4, 4) == 1);
    }
    {
        Dinic f(2);
        f.add_edge(1, 2, LLONG_MAX);
        CHECK(f.max_flow(1, 1) == 0);
        CHECK(f.max_flow(1, 2) == LLONG_MAX);
        CHECK(f.max_flow(2, 1, 10) == 10);
        CHECK(f.max_flow(1, 2) == 10);
        CHECK(remove_flow_edge(f, 1, 2, 1) == LLONG_MAX);
    }
    {
        int n = 200000;
        Dinic f(n);
        for (int i = 1; i < n; ++i) f.add_edge(i, i + 1, 3);
        CHECK(f.max_flow(1, n) == 3);
    }
    CHECK(maximum_closure({0, 3, LLONG_MIN}, {{1, 2}}).first == 0);
    auto tied = maximum_closure({0, LLONG_MAX, LLONG_MIN}, {{1, 2}});
    CHECK(tied.first == 0 && tied.second.empty());
    CHECK(densest_subgraph(0, {}).empty());
    stress("graph_flow", check_flow);
    stress("graph_vertex_cut", check_vertex_cut);
    stress("graph_closure", check_closure);
}
