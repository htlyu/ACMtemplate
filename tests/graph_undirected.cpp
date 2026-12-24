#include "tests/test.hpp"
#include "algo/graph/lowlink.hpp"
#include "algo/graph/bipartite_coloring.hpp"
#include "algo/graph/block_cut_paths.hpp"
#include "algo/graph/cactus.hpp"
#include "algo/graph/euler_path.hpp"
#include "algo/graph/triangles.hpp"

using Edges = vector<array<int, 2>>;
using Matrix = vector<vector<char>>;

static Edges random_edges(mt19937_64& rng, int n, int m) {
    Edges edges(m);
    record_case(n, m);
    for (auto& [u, v] : edges) {
        u = rnd(rng, 1, n);
        v = rnd(rng, 1, n);
        record_case(u, v);
    }
    return edges;
}

static Matrix adjacency(int n, const Edges& edges) {
    Matrix g(n + 1, vector<char>(n + 1));
    for (auto [u, v] : edges) g[u][v] = g[v][u] = true;
    return g;
}

static void closure(Matrix& g) {
    int n = ssize(g) - 1;
    for (int i = 1; i <= n; ++i) g[i][i] = true;
    for (int k = 1; k <= n; ++k)
        for (int u = 1; u <= n; ++u)
            for (int v = 1; v <= n; ++v) g[u][v] |= g[u][k] && g[k][v];
}

static int components(int n, const Edges& edges, int removed_vertex = 0,
                      int removed_edge = 0) {
    Matrix g(n + 1, vector<char>(n + 1));
    for (int id = 1; id <= ssize(edges); ++id) {
        auto [u, v] = edges[id - 1];
        if (removed_edge == id || removed_vertex == u || removed_vertex == v) continue;
        g[u][v] = g[v][u] = true;
    }
    closure(g);
    int ans = 0;
    for (int i = 1; i <= n; ++i)
        if (i != removed_vertex && count(g[i].begin(), g[i].begin() + i, 1) == 0) ++ans;
    return ans;
}

static void check_lowlink(mt19937_64& rng) {
    int n = rnd(rng, 1, 7), m = rnd(rng, 0, 13);
    Edges edges = random_edges(rng, n, m);
    Lowlink low(n, edges);
    int parts = components(n, edges);
    CHECK(ssize(low.roots) == parts);
    for (int i = 1; i <= n; ++i) CHECK(low.cut[i] == (components(n, edges, i) > parts));
    vector<int> assigned(m + 1);
    for (auto& group : low.blocks)
        for (int id : group) ++assigned[id];
    Edges remaining;
    Matrix directed(n + 1, vector<char>(n + 1));
    for (int id = 1; id <= m; ++id) {
        auto [a, b] = edges[id - 1];
        CHECK(assigned[id] == (a != b));
        auto [u, v] = low.orientation[id];
        CHECK((u == a && v == b) || (u == b && v == a));
        directed[u][v] = true;
        CHECK(low.bridge[id] == (components(n, edges, 0, id) > parts));
        if (!low.bridge[id]) remaining.push_back({a, b});
    }
    CHECK(components(n, remaining) == low.count);
    auto undirected = adjacency(n, remaining);
    closure(undirected);
    closure(directed);
    for (int u = 1; u <= n; ++u)
        for (int v = 1; v <= n; ++v) {
            CHECK(undirected[u][v] == (low.component[u] == low.component[v]));
            CHECK(undirected[u][v] == (directed[u][v] && directed[v][u]));
        }

    auto graph = adjacency(n, edges);
    vector<int> w(n + 1);
    for (int& x : w) x = rnd(rng, -8, 8);
    for (int u = 1; u <= n; ++u) record_case("weight", u, w[u]);
    BlockCutPaths paths(w, edges);
    for (int s = 1; s <= n; ++s) {
        int index = rnd(rng, 1, n);
        w[index] = rnd(rng, -9, 9);
        record_case("set", index, w[index]);
        paths.set(index, w[index]);
        vector<int> all(n + 1, -1), some(n + 1);
        auto dfs = [&](auto&& self, int u, int mask) -> void {
            all[u] &= mask;
            some[u] |= mask;
            for (int v = 1; v <= n; ++v)
                if (graph[u][v] && !(mask >> v & 1)) self(self, v, mask | (1LL << v));
        };
        dfs(dfs, s, 1LL << s);
        for (int t = 1; t <= n; ++t) {
            auto result = paths.minimum(s, t);
            if (!some[t]) {
                CHECK(!result && paths.mandatory(s, t) == 0);
                continue;
            }
            int best = LLONG_MAX;
            for (int i = 1; i <= n; ++i)
                if (some[t] >> i & 1) best = min(best, w[i]);
            CHECK(result == best);
            CHECK(paths.mandatory(s, t) == popcount(static_cast<u64>(all[t])));
        }
    }
}

static void check_cactus(mt19937_64& rng) {
    int n = rnd(rng, 1, 14);
    vector<array<int, 3>> edges;
    auto add = [&](int u, int v) {
        if (rng() & 1) swap(u, v);
        edges.push_back({u, v, rnd(rng, 0, 15)});
    };
    for (int i = 2; i <= n;) {
        int root = rnd(rng, 1, i - 1), end = rnd(rng, i, min(n, i + 4));
        if (rng() % 5 == 0) {
            ++i;
            continue;
        }
        add(root, i);
        for (int j = i; j < end; ++j) add(j, j + 1);
        if (rng() & 1) add(end, root);
        if (rng() % 5 == 0) add(i, i);
        i = end + 1;
    }
    shuffle(edges.begin(), edges.end(), rng);
    record_case(n, edges.size());
    for (auto [u, v, w] : edges) record_case(u, v, w);
    Cactus cactus(n, edges);
    for (int s = 1; s <= n; ++s) {
        vector<int> d(n + 1, 1000000);
        d[s] = 0;
        for (int i = 1; i < n; ++i)
            for (auto [u, v, w] : edges) {
                d[u] = min(d[u], d[v] + w);
                d[v] = min(d[v], d[u] + w);
            }
        for (int t = 1; t <= n; ++t)
            CHECK(cactus.distance(s, t) == (d[t] == 1000000 ? -1 : d[t]));
    }
}

static bool brute_trail(int n, const Edges& edges, bool directed, bool circuit) {
    int m = ssize(edges);
    for (int s = 1; s <= n; ++s) {
        vector<vector<char>> dp(1LL << m, vector<char>(n + 1));
        dp[0][s] = true;
        for (int mask = 0; mask < (1LL << m); ++mask)
            for (int j = 0; j < m; ++j) {
                if (mask >> j & 1) continue;
                auto [u, v] = edges[j];
                int to = mask | (1LL << j);
                if (dp[mask][u]) dp[to][v] = true;
                if (!directed && dp[mask][v]) dp[to][u] = true;
            }
        for (int v = 1; v <= n; ++v)
            if ((!circuit || s == v) && dp.back()[v]) return true;
    }
    return false;
}

static void check_euler(mt19937_64& rng) {
    int n = rnd(rng, 1, 6), m = rnd(rng, 0, 8);
    auto edges = random_edges(rng, n, m);
    for (bool directed : {false, true})
        for (bool circuit : {false, true}) {
            auto result = euler_path(n, edges, directed, circuit);
            CHECK(result.has_value() == brute_trail(n, edges, directed, circuit));
            if (!result) continue;
            CHECK(ssize(result->vertices) == m + 1 && ssize(result->edges) == m);
            if (circuit) CHECK(result->vertices.front() == result->vertices.back());
            vector<char> seen(m + 1);
            for (int i = 0; i < m; ++i) {
                int id = result->edges[i];
                CHECK(1 <= abs(id) && abs(id) <= m && !seen[abs(id)]);
                seen[abs(id)] = true;
                auto [u, v] = edges[abs(id) - 1];
                if (directed) CHECK(id > 0);
                if (id < 0) swap(u, v);
                CHECK(result->vertices[i] == u && result->vertices[i + 1] == v);
            }
        }
}

static void check_simple(mt19937_64& rng) {
    int n = rnd(rng, 1, 8);
    auto edges = random_edges(rng, n, rnd(rng, 0, 24));
    auto g = adjacency(n, edges);
    int count = 0;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j < i; ++j)
            for (int k = 1; k < j; ++k) count += g[i][j] && g[j][k] && g[k][i];
    CHECK(count_triangles(n, edges) == count);
    bool exists = false;
    for (int mask = 0; mask < (1LL << n); ++mask) {
        bool ok = true;
        for (auto [u, v] : edges) ok &= ((mask >> (u - 1)) ^ (mask >> (v - 1))) & 1;
        exists |= ok;
    }
    auto color = bipartite_coloring(n, edges);
    CHECK(color.has_value() == exists);
    if (color)
        for (auto [u, v] : edges) CHECK((*color)[u] != (*color)[v]);
}

void test() {
    CHECK(euler_path(0, {})->vertices.empty());
    CHECK(Lowlink(0, {}).count == 0);
    BlockCutPaths paths({0, LLONG_MAX, LLONG_MIN, 0}, {{1, 2}, {2, 3}, {3, 1}});
    CHECK(paths.minimum(1, 3) == LLONG_MIN);
    paths.set(2, LLONG_MAX);
    CHECK(paths.minimum(1, 2) == 0);
    paths.set(1, LLONG_MIN);
    CHECK(paths.minimum(2, 3) == LLONG_MIN);
    CHECK(Cactus(3, {{1, 2, LLONG_MAX}, {2, 3, 8}}).distance(1, 3) ==
          static_cast<i128>(LLONG_MAX) + 8);
    bool rejected = false;
    try {
        Cactus(2, {{1, 2, 1}, {1, 2, 2}, {1, 2, 3}});
    } catch (const invalid_argument&) {
        rejected = true;
    }
    CHECK(rejected);
    {
        int n = 200000;
        Edges chain;
        for (int i = 1; i < n; ++i) chain.push_back({i, i + 1});
        CHECK(Lowlink(n, chain).count == n);
        CHECK(ssize(euler_path(n, chain, true)->edges) == n - 1);
    }
    stress("graph_lowlink", check_lowlink);
    stress("graph_cactus", check_cactus);
    stress("graph_euler", check_euler);
    stress("graph_undirected", check_simple);
}
