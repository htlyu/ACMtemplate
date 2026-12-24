#include "tests/test.hpp"
#include "algo/tree/virtual_tree.hpp"
#include "algo/tree/centroid_pairs.hpp"
#include "algo/graph/weighted_graph.hpp"
#include "algo/tree/virtual_colors.hpp"
#include "algo/tree/virtual_cut.hpp"

vector<vector<int>> make_tree(mt19937_64& rng, int n) {
    vector<vector<int>> g(n + 1);
    ostringstream trace;
    for (int u = 2; u <= n; ++u) {
        int v = rnd(rng, 1, u - 1);
        g[u].push_back(v);
        g[v].push_back(u);
        trace << v << ' ';
    }
    record_case(n, trace.str());
    return g;
}

void test_centroid(mt19937_64& rng) {
    int n = rnd(rng, 1, 38), limit = rnd(rng, -20, 20);
    WeightedGraph g(n + 1);
    ostringstream trace;
    for (int u = 2; u <= n; ++u) {
        int v = rnd(rng, 1, u - 1), w = rnd(rng, -8, 8);
        g[u].push_back({v, w});
        g[v].push_back({u, w});
        trace << v << ',' << w << ' ';
    }
    record_case(n, limit, trace.str());
    int pairs = 0;
    for (int s = 1; s <= n; ++s) {
        auto walk = [&](auto&& self, int u, int p, int d) -> void {
            pairs += u > s && d <= limit;
            for (auto [v, w, id] : g[u])
                if (v != p) self(self, v, u, d + w);
        };
        walk(walk, s, 0, 0);
    }
    CHECK(centroid_pairs(g, limit) == pairs);
}

void test_virtual(mt19937_64& rng) {
    int n = rnd(rng, 1, 30), root = rnd(rng, 1, n);
    auto g = make_tree(rng, n);
    Hld h(g, root);
    vector<int> keys(rnd(rng, 0, 18));
    for (int& u : keys) u = rnd(rng, 1, n);
    VirtualTree t(h, keys);
    CHECK(t.id.size() == keys.size());
    for (int i = 0; i < ssize(keys); ++i) {
        CHECK(t.id[i] == t.index(h, keys[i]));
        CHECK(t.node[t.id[i]] == keys[i]);
    }
    set<int> want{root};
    for (int u : keys)
        for (int v : keys) want.insert(h.lca(u, v));
    CHECK(ssize(t.node) == ssize(want) + 1);
    for (int u = 1; u <= n; ++u) {
        int i = t.index(h, u);
        CHECK((i != 0) == want.contains(u));
        if (!i) continue;
        CHECK(t.node[i] == u && t.parent[i] < i);
        int p = h.parent[u];
        while (p && !want.contains(p)) p = h.parent[p];
        CHECK(t.node[t.parent[i]] == p);
    }
}

void test_cut(mt19937_64& rng) {
    int n = rnd(rng, 1, 10);
    auto g = make_tree(rng, n);
    Hld h(g);
    vector<int> cost(n + 1, LLONG_MAX), edge(n + 1), keys;
    for (int u = 2; u <= n; ++u) {
        edge[u] = rnd(rng, 0, 20);
        cost[u] = min(edge[u], cost[h.parent[u]]);
        for (int k = rnd(rng, 0, 2); k; --k) keys.push_back(u);
    }
    int best = LLONG_MAX;
    for (int mask = 0; mask < (1LL << (n - 1)); ++mask) {
        int sum = 0;
        vector<bool> reached(n + 1);
        reached[1] = true;
        for (int u = 2; u <= n; ++u) {
            if (mask >> (u - 2) & 1)
                sum += edge[u];
            else
                reached[u] = reached[h.parent[u]];
        }
        if (ranges::none_of(keys, [&](int u) { return reached[u]; }))
            best = min(best, sum);
    }
    CHECK(virtual_cut(h, cost, keys) == best);
    CHECK(virtual_cut(h, cost, {1}) == -1);
}

void test_colors(mt19937_64& rng) {
    int n = rnd(rng, 1, 45), k = rnd(rng, 1, n);
    auto g = make_tree(rng, n);
    Hld h(g, rnd(rng, 1, n));
    vector<int> order(n), color(n + 1), targets(rnd(rng, 0, 40));
    iota(order.begin(), order.end(), 1LL);
    shuffle(order.begin(), order.end(), rng);
    vector<array<int, 2>> starts;
    for (int i = 0; i < k; ++i) {
        starts.push_back({order[i], rnd(rng, 1, 5)});
        color[order[i]] = i + 1;
    }
    for (int& u : targets) u = rnd(rng, 1, n);
    // 在原树上逐轮、逐色、逐层扩展，已占领的点不会易主。
    int uncolored = n - k;
    while (uncolored)
        for (int i = 0; i < k; ++i) {
            for (int j = 1; j <= starts[i][1]; ++j) {
                vector<int> add;
                for (int u = 1; u <= n; ++u)
                    if (color[u] == i + 1)
                        for (int v : g[u])
                            if (!color[v]) add.push_back(v);
                for (int v : add)
                    if (!color[v]) color[v] = i + 1, --uncolored;
                if (add.empty()) break;
            }
        }
    vector<int> ans;
    for (int u : targets) ans.push_back(color[u]);
    CHECK(virtual_colors(h, starts, targets) == ans);
}

void test() {
    Hld empty(vector<vector<int>>{});
    CHECK(virtual_cut(empty, {}, {}) == 0);
    CHECK(virtual_colors(empty, {}, {}).empty());
    CHECK(centroid_pairs({}, 0) == 0);
    CHECK(centroid_pairs(weighted_graph(3, {{1, 2, 5}, {2, 3, -5}}, true), 0) == 2);
    for (int n : {511, 512, 513, 4097}) {
        WeightedGraph g(n + 1);
        for (int i = 2; i <= n; ++i) {
            int w = i % 2 ? LLONG_MIN : LLONG_MAX;
            g[1].push_back({i, w});
            g[i].push_back({1, w});
        }
        int neg = (n - 1) / 2, pos = n - 1 - neg;
        CHECK(centroid_pairs(g, -1) == neg + neg * pos + neg * (neg - 1) / 2);
        CHECK(centroid_pairs(g, LLONG_MIN) == neg + neg * (neg - 1) / 2);
        CHECK(centroid_pairs(g, LLONG_MAX) == n - 1 + neg * pos + neg * (neg - 1) / 2);
    }
    CHECK(centroid_pairs(weighted_graph(3, {{1, 2, LLONG_MIN}, {2, 3, LLONG_MIN}}, true),
                         LLONG_MIN) == 3);
    Hld path({{}, {2}, {1, 3}, {2, 4}, {3}}, 4);
    CHECK(VirtualTree(path, {1, 1, 4, 3, 3, 4}).id == vector<int>({3, 3, 1, 2, 2, 1}));
    CHECK(virtual_cut(path, {0, 1, 5, 5, 0}, {3, 2, 1, 3}) == 5);
    CHECK(virtual_colors(path, {{1, 2}, {4, 1}}, {2, 3}) == vector<int>({1, 1}));
    CHECK(virtual_colors(path, {{1, LLONG_MAX}, {2, 1}}, {3, 4, 3}) ==
          vector<int>({2, 2, 2}));
    Hld star({{}, {2, 3}, {1}, {1}});
    CHECK(virtual_cut(star, {0, 0, LLONG_MAX, LLONG_MAX}, {3, 2, 3}) ==
          static_cast<i128>(LLONG_MAX) * 2);
    CHECK(virtual_colors(star, {{3, 1}, {2, LLONG_MAX}}, {1, 2, 3}) ==
          vector<int>({1, 2, 1}));
    {
        int n = 50000;
        WeightedGraph chain(n + 1);
        for (int i = 1; i < n; ++i) {
            chain[i].push_back({i + 1, 1});
            chain[i + 1].push_back({i, 1});
        }
        CHECK(centroid_pairs(chain, 2) == 2 * n - 3);
    }
    stress("centroid_pairs", test_centroid);
    stress("virtual_tree", test_virtual);
    stress("virtual_cut", test_cut);
    stress("virtual_colors", test_colors);
}
