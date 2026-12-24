#include "tests/test.hpp"
#include "algo/graph/minimum_ones.hpp"
#include "algo/graph/dijkstra.hpp"
#include "algo/graph/scc.hpp"
#include "algo/graph/two_sat.hpp"
#include "algo/graph/segment_graph.hpp"
#include "algo/graph/difference_constraints.hpp"
#include "algo/graph/range_sat.hpp"
#include "algo/graph/sparse_graph.hpp"
#include "algo/graph/topological_sort.hpp"

using Graph = vector<vector<int>>;

static vector<char> reachable(const Graph& g, int s) {
    vector<char> seen(g.size());
    vector<int> q{s};
    seen[s] = true;
    for (int i = 0; i < ssize(q); ++i)
        for (int v : g[q[i]])
            if (!seen[v]) {
                seen[v] = true;
                q.push_back(v);
            }
    return seen;
}

static void check_directed(mt19937_64& rng) {
    int n = rnd(rng, 1, 6);
    Graph g(n + 1);
    for (int m = rnd(rng, 0, 12); m; --m) g[rnd(rng, 1, n)].push_back(rnd(rng, 1, n));
    record_case(n);
    for (int u = 1; u <= n; ++u)
        for (int v : g[u]) record_case(u, v);
    Scc scc(g);
    auto dag = scc.condensation(g);
    set<int> components(scc.id.begin() + 1, scc.id.end());
    CHECK(ssize(components) == scc.count);
    for (int u = 1; u <= n; ++u) {
        auto seen = reachable(g, u), compressed = reachable(dag, scc.id[u]);
        for (int v = 1; v <= n; ++v) {
            CHECK(seen[v] == compressed[scc.id[v]]);
            CHECK((scc.id[u] == scc.id[v]) == (seen[v] && reachable(g, v)[u]));
            if (seen[v]) CHECK(scc.id[u] >= scc.id[v]);
        }
    }

    vector<int> perm(n), pos(n + 1), first;
    vector<vector<int>> valid;
    iota(perm.begin(), perm.end(), 1LL);
    do {
        for (int i = 0; i < n; ++i) pos[perm[i]] = i;
        bool ok = true;
        for (int u = 1; u <= n; ++u)
            for (int v : g[u]) ok &= pos[u] < pos[v];
        if (ok) {
            valid.push_back(perm);
            if (first.empty() || first > pos) first = pos;
        }
    } while (next_permutation(perm.begin(), perm.end()));
    auto any = topological_sort(g);
    auto small = topological_sort(g, TopologicalOrder::Smallest);
    auto large = topological_sort(g, TopologicalOrder::Largest);
    auto early = topological_sort(g, TopologicalOrder::Early);
    if (valid.empty()) {
        CHECK(!any && !small && !large && !early);
    } else {
        CHECK(any && find(valid.begin(), valid.end(), *any) != valid.end());
        CHECK(small == valid.front() && large == valid.back());
        CHECK(early);
        for (int i = 0; i < n; ++i) CHECK(first[(*early)[i]] == i);
    }
}

static void check_constraints(mt19937_64& rng) {
    int n = rnd(rng, 1, 7), base = rnd(rng, -3, 3);
    vector<array<int, 3>> edges, limits;
    for (int m = rnd(rng, 0, 12); m; --m) {
        int u = rnd(rng, 1, n), v = rnd(rng, 1, n);
        edges.push_back({u, v, rnd(rng, 0, 2)});
        if (u > v) swap(u, v);
        limits.push_back({u, v, rnd(rng, -1, v - u + 2)});
    }
    record_case(n, base);
    for (auto [u, v, w] : edges) record_case("edge", u, v, w);
    for (auto [l, r, k] : limits) record_case("limit", l, r, k);
    vector<int> d(n + 1, base);
    bool changed = false;
    for (int i = 1; i <= n; ++i) {
        auto next = d;
        for (auto [u, v, w] : edges) next[v] = max(next[v], d[u] + w);
        changed = next != d;
        d.swap(next);
    }
    d[0] = 0;
    auto x = least_assignment(n, edges, base);
    CHECK(!x == changed);
    if (x) CHECK(*x == d);

    auto valid = [&](const vector<int>& values) {
        for (auto [l, r, k] : limits)
            if (accumulate(values.begin() + l, values.begin() + r + 1, 0LL) < k)
                return false;
        return true;
    };
    int best = n + 1;
    for (int mask = 0; mask < (1LL << n); ++mask) {
        vector<int> values(n + 1);
        for (int i = 1; i <= n; ++i) values[i] = mask >> (i - 1) & 1;
        if (valid(values)) best = min<int>(best, popcount(static_cast<u64>(mask)));
    }
    auto bits = minimum_ones(n, limits);
    CHECK(!bits == (best > n));
    if (bits) {
        for (int v : *bits) CHECK(v == 0 || v == 1);
        CHECK(valid(*bits) && accumulate(bits->begin(), bits->end(), 0LL) == best);
    }
}

static void check_sat(mt19937_64& rng) {
    int n = rnd(rng, 1, 8);
    auto literal = [&]() { return rnd(rng, 1, n) * (rng() & 1 ? 1 : -1); };
    TwoSat sat(n);
    vector<array<int, 2>> clauses;
    vector<int> targets(n + 1);
    generate(targets.begin() + 1, targets.end(), literal);
    record_case(n);
    for (int i = 1; i <= n; ++i) record_case("target", i, targets[i]);
    RangeSat ranges(sat, targets);
    for (int m = rnd(rng, 0, 8); m; --m) {
        int x = literal(), y = literal(), op = rnd(rng, 0, 3);
        if (op == 0) {
            record_case("force", x);
            sat.force(x);
            clauses.push_back({x, x});
        } else if (op == 1) {
            record_case("or", x, y);
            sat.add_or(x, y);
            clauses.push_back({x, y});
        } else if (op == 2) {
            vector<int> group(rnd(rng, 0, n + 1));
            generate(group.begin(), group.end(), literal);
            record_case("at_most_one", group.size());
            for (int item : group) record_case(item);
            sat.at_most_one(group);
            for (int i = 0; i < ssize(group); ++i)
                for (int j = 0; j < i; ++j) clauses.push_back({-group[i], -group[j]});
        } else {
            int l = rnd(rng, 1, n), r = rnd(rng, l - 1, n);
            record_case("imply", x, l, r);
            ranges.imply(x, l, r);
            for (int i = l; i <= r; ++i) clauses.push_back({-x, targets[i]});
        }
    }
    auto valid = [&](const vector<int>& values) {
        auto val = [&](int x) { return values[abs(x)] == (x > 0); };
        for (auto [x, y] : clauses)
            if (!val(x) && !val(y)) return false;
        return true;
    };
    bool exists = false;
    for (int mask = 0; mask < (1LL << n); ++mask) {
        vector<int> values(n + 1);
        for (int i = 1; i <= n; ++i) values[i] = mask >> (i - 1) & 1;
        exists |= valid(values);
    }
    auto result = sat.solve();
    CHECK(result.has_value() == exists);
    if (exists) CHECK(valid(*result));
    CHECK(sat.solve() == result);
}

static void check_ranges(mt19937_64& rng) {
    int n = rnd(rng, 1, 13), s = rnd(rng, 1, n);
    record_case(n, s);
    WeightedGraph g(n + 1);
    SegmentGraph tree(n);
    SparseGraph st(n);
    for (int m = rnd(rng, 0, 24); m; --m) {
        int a = rnd(rng, 1, n), b = rnd(rng, a, n);
        int c = rnd(rng, 1, n), d = rnd(rng, c, n), w = rnd(rng, 0, 15);
        record_case(a, b, c, d, w);
        tree.add(a, b, c, d, w);
        st.add(a, b, c, d, w);
        for (int i = a; i <= b; ++i)
            for (int j = c; j <= d; ++j) g[i].push_back({j, w});
    }
    auto expected = dijkstra(g, s).dist;
    auto x = dijkstra(tree.g, s).dist, y = dijkstra(st.g, s).dist;
    for (int i = 1; i <= n; ++i) CHECK(x[i] == expected[i] && y[i] == expected[i]);
}

void test() {
    // 穷举长度 4 每个区间的所有合法下界组合，包含全部约束重叠的情形。
    vector<array<int, 3>> bounds;
    for (int l = 1; l <= 4; ++l)
        for (int r = l; r <= 4; ++r) bounds.push_back({l, r, 0});
    auto enumerate = [&](auto&& self, int i) -> void {
        if (i < ssize(bounds)) {
            auto& [l, r, k] = bounds[i];
            for (k = 0; k <= r - l + 1; ++k) self(self, i + 1);
            return;
        }
        auto ans = minimum_ones(4, bounds);
        CHECK(ans);
        for (auto [l, r, k] : bounds)
            CHECK(accumulate(ans->begin() + l, ans->begin() + r + 1, 0LL) >= k);
        int best = 4;
        for (u64 s = 0; s < 16; ++s) {
            bool ok = true;
            for (auto [l, r, k] : bounds)
                if (popcount((s >> (l - 1)) & ((1ULL << (r - l + 1)) - 1)) < k)
                    ok = false;
            if (ok) best = min<int>(best, popcount(s));
        }
        CHECK(accumulate(ans->begin(), ans->end(), 0LL) == best);
    };
    enumerate(enumerate, 0);
    CHECK(!minimum_ones(1, {{1, 1, LLONG_MAX}}));
    CHECK(minimum_ones(1, {{1, 1, LLONG_MIN}}) == vector<int>({0, 0}));
    CHECK(topological_sort({})->empty());
    CHECK(Scc(Graph(1)).count == 0);
    CHECK(topological_sort(Graph(1))->empty());
    CHECK(TwoSat(0).solve().has_value());
    TwoSat aux(1);
    int y = aux.new_variable();
    aux.force(y);
    CHECK(aux.solve()->size() == 2);
    aux.force(-y);
    CHECK(!aux.solve());
    CHECK(SegmentGraph(0).g.size() == 1);
    CHECK(SparseGraph(0).g.size() == 1);
    TwoSat sat(0);
    RangeSat range(sat, {0});
    CHECK(minimum_ones(0, {}).value() == vector<int>{0});
    {
        int n = 200000;
        Graph chain(n + 1);
        for (int i = 1; i < n; ++i) chain[i].push_back(i + 1);
        CHECK(Scc(chain).count == n);
        chain[n].push_back(1);
        CHECK(Scc(chain).count == 1);
    }
    stress("graph_directed", check_directed);
    stress("graph_constraints", check_constraints);
    stress("graph_sat", check_sat);
    stress("graph_ranges", check_ranges);
}
