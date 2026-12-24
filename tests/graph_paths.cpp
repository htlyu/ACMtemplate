#include "tests/test.hpp"
#include "algo/graph/dense_dijkstra.hpp"
#include "algo/graph/weighted_graph.hpp"
#include "algo/graph/floyd.hpp"
#include "algo/graph/min_cycle.hpp"
#include "algo/graph/min_plus.hpp"
#include "algo/graph/dijkstra.hpp"
#include "algo/graph/floyd_power.hpp"
#include "algo/graph/layered_paths.hpp"
#include "algo/graph/replacement_paths.hpp"
#include "algo/graph/residue_paths.hpp"
#include "algo/graph/signed_paths.hpp"
#include "algo/graph/spfa.hpp"

using Edges = vector<array<int, 3>>;
using Matrix = vector<vector<int>>;

static Edges random_edges(mt19937_64& rng, int n, int m, int lowest = 0) {
    Edges edges;
    for (int i = 0; i < m; ++i)
        edges.push_back({rnd(rng, 1, n), rnd(rng, 1, n), rnd(rng, lowest, 6)});
    return edges;
}

// 允许使用至多 k 次免单或取反，逐轮限制路径边数。
static vector<int> walk_dp(int n, const Edges& edges, int s, int k, int multiplier) {
    Matrix d(k + 1, vector<int>(n + 1, graph_inf));
    d[0][s] = 0;
    for (int i = 1; i < n * (k + 1); ++i) {
        auto prev = d;
        for (int j = 0; j <= k; ++j)
            for (auto [u, v, w] : edges) {
                if (prev[j][u] == graph_inf) continue;
                d[j][v] = min(d[j][v], prev[j][u] + w);
                if (j < k) d[j + 1][v] = min(d[j + 1][v], prev[j][u] + multiplier * w);
            }
        if (prev == d) break;
    }
    for (int j = 1; j <= k; ++j)
        for (int i = 1; i <= n; ++i) d[0][i] = min(d[0][i], d[j][i]);
    return d[0];
}

static vector<int> undirected_dist(int n, Edges e, int s) {
    int m = ssize(e);
    for (int i = 0; i < m; ++i) {
        auto [u, v, w] = e[i];
        e.push_back({v, u, w});
    }
    return walk_dp(n, e, s, 0, 0);
}

static void check_paths(mt19937_64& rng) {
    int n = rnd(rng, 1, 6), m = rnd(rng, 0, 10);
    int s = rnd(rng, 1, n), t = rnd(rng, 1, n);
    auto edges = random_edges(rng, n, m);
    record_case(n, m, s, t);
    for (auto [u, v, w] : edges) record_case(u, v, w);
    auto p = dijkstra(weighted_graph(n, edges, true), s);
    auto expected = undirected_dist(n, edges, s);
    CHECK(p.dist == expected);
    Matrix g(n + 1, vector<int>(n + 1, graph_inf));
    for (auto [u, v, w] : edges) g[u][v] = g[v][u] = min(g[u][v], w);
    CHECK(dense_dijkstra(g, s) == expected);
    auto [best_cycle, dist] = min_cycle(n, edges);
    CHECK(dist[s] == expected);

    // 枚举所有包含这些端点的简单环。
    int cycle = graph_inf;
    for (int start = 1; start <= n; ++start) {
        auto dfs = [&](auto&& self, int u, int mask, int sum) -> void {
            for (int v = 1; v <= n; ++v) {
                if (g[u][v] == graph_inf) continue;
                if (v == start && popcount(static_cast<u64>(mask)) >= 3)
                    cycle = min(cycle, sum + g[u][v]);
                if (!(mask >> v & 1)) self(self, v, mask | (1LL << v), sum + g[u][v]);
            }
        };
        dfs(dfs, start, 1LL << start, 0);
    }
    CHECK(best_cycle == cycle);

    // 枚举边集，找出保持所有可达点最短距离的最小权树。
    vector<char> seen(n + 1);
    int tree_weight = 0, best = graph_inf;
    for (int v : p.order) {
        CHECK(!seen[v]);
        seen[v] = true;
        if (v == s) continue;
        CHECK(seen[p.parent[v]] && p.edge[v] > 0 && p.edge[v] <= m);
        auto [a, b, w] = edges[p.edge[v] - 1];
        if (b != v) swap(a, b);
        CHECK(b == v && a == p.parent[v]);
        CHECK(expected[a] + w == expected[v]);
        tree_weight += w;
    }
    for (int u = 1; u <= n; ++u) CHECK(seen[u] == (expected[u] != graph_inf));
    for (int mask = 0; mask < (1LL << m); ++mask) {
        if (popcount(static_cast<u64>(mask)) != ssize(p.order) - 1) continue;
        Edges sub;
        int weight = 0;
        for (int j = 0; j < m; ++j)
            if (mask >> j & 1) {
                sub.push_back(edges[j]);
                weight += edges[j][2];
            }
        if (weight < best && undirected_dist(n, sub, s) == expected) best = weight;
    }
    CHECK(tree_weight == best);

    ReplacementPaths paths(n, edges, s, t);
    for (int id = 1; id <= m; ++id) {
        auto e = edges;
        e.erase(e.begin() + id - 1);
        CHECK(paths.query(id) == undirected_dist(n, e, s)[t]);
        e.push_back(edges[id - 1]);
        int weight = rnd(rng, 0, 10);
        record_case("query", id, weight);
        for (int w : {0LL, weight, 100LL}) {
            e.back()[2] = w;
            CHECK(paths.query(id, w) == undirected_dist(n, e, s)[t]);
        }
    }
}

static void check_signed(mt19937_64& rng) {
    int n = rnd(rng, 1, 7), m = rnd(rng, 0, 16);
    auto edges = random_edges(rng, n, m, -5);
    record_case(n, m);
    for (auto [u, v, w] : edges) record_case(u, v, w);
    auto g = weighted_graph(n, edges);
    Matrix d(n + 1, vector<int>(n + 1, graph_inf));
    for (int u = 0; u <= n; ++u) d[0][u] = d[u][u] = 0;
    for (auto [u, v, w] : edges) d[u][v] = min(d[u][v], w);
    for (int k = 1; k <= n; ++k)
        for (int u = 0; u <= n; ++u)
            for (int v = 1; v <= n; ++v)
                if (d[u][k] != graph_inf && d[k][v] != graph_inf)
                    d[u][v] = min(d[u][v], d[u][k] + d[k][v]);
    for (int s = 0; s <= n; ++s) {
        d[s][0] = graph_inf;
        bool cycle = false;
        for (int u = 1; u <= n; ++u)
            if (d[s][u] != graph_inf && d[u][u] < 0) cycle = true;
        auto a = bellman_ford(n, edges, s), b = spfa(g, s);
        CHECK(!a == cycle && !b == cycle);
        if (!cycle) CHECK(*a == d[s] && *b == d[s]);
        if (!s && !cycle) {
            auto f = floyd(n, edges);
            for (int i = 1; i <= n; ++i) CHECK(f[i] == d[i]);
        }
    }
}

void test() {
    CHECK(dijkstra({}, 0).dist.empty());
    CHECK(dense_dijkstra({}, 0).empty());
    CHECK(free_edge_paths(WeightedGraph(1), 0, 0) == vector<int>{graph_inf});
    CHECK(min_plus({}, {}).empty());
    CHECK(discount_paths(0, {}, 4).size() == 1);
    auto g = weighted_graph(3, {{1, 3, 5}, {1, 2, 4}, {2, 3, 1}}, true);
    CHECK(dijkstra(g, 1).edge[3] == 3);
    g = weighted_graph(4, {{1, 2, 6}, {1, 3, 5}, {3, 4, 1}, {2, 4, 0}}, true);
    CHECK(dijkstra(g, 1).parent[2] == 4);
    Edges big = {{1, 2, LLONG_MAX - 1}, {2, 3, 100}, {1, 3, LLONG_MAX - 10}};
    CHECK(dijkstra(weighted_graph(3, big), 1).dist[3] == LLONG_MAX - 10);
    CHECK(min_cycle(3, big).first == graph_inf);
    CHECK(ReplacementPaths(3, big, 1, 3).query(3) == graph_inf);
    Edges negative = {{1, 2, LLONG_MIN}, {2, 1, -1}};
    CHECK(!bellman_ford(2, negative, 1));
    CHECK(!spfa(weighted_graph(2, negative), 1));
    CHECK(spfa(weighted_graph(3, negative), 3));
    CHECK(ResiduePaths({}).count(-9, 9) == 1);
    CHECK(ResiduePaths({1}).count(LLONG_MIN, LLONG_MAX) == static_cast<i128>(1) << 63);
    CHECK(ResiduePaths({2, LLONG_MAX}).count(LLONG_MAX, LLONG_MAX) == 1);
    stress("graph_paths", check_paths);
    stress("graph_signed_paths", check_signed);
    stress("graph_layered", [](mt19937_64& rng) {
        int n = rnd(rng, 1, 5), m = rnd(rng, 0, 12), k = rnd(rng, 0, 5);
        auto edges = random_edges(rng, n, m);
        record_case(n, m, k);
        for (auto [u, v, w] : edges) record_case(u, v, w);
        auto g = weighted_graph(n, edges);
        auto discount = discount_paths(n, edges, k);
        for (int s = 1; s <= n; ++s) {
            CHECK(discount[s] == walk_dp(n, edges, s, k, -1));
            CHECK(free_edge_paths(g, s, k) == walk_dp(n, edges, s, k, 0));
        }
    });
    stress("graph_residues", [](mt19937_64& rng) {
        vector<int> a(rnd(rng, 0, 7));
        for (int& x : a) x = rnd(rng, 0, 20);
        int l = rnd(rng, -10, 50), r = rnd(rng, l, 80);
        record_case(a.size(), l, r);
        for (int x : a) record_case(x);
        vector<char> dp(81);
        dp[0] = true;
        for (int i = 1; i <= 80; ++i)
            for (int x : a)
                if (i >= x && dp[i - x]) dp[i] = true;
        int expected = 0;
        for (int i = max(l, 0LL); i <= r; ++i) expected += dp[i];
        CHECK(ResiduePaths(a).count(l, r) == expected);
    });
}
