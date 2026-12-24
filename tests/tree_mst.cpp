#include "tests/test.hpp"
#include "algo/tree/boruvka.hpp"
#include "algo/tree/kruskal_tree.hpp"
#include "algo/tree/prim.hpp"

using Edges = vector<array<int, 3>>;

Edges random_edges(mt19937_64& rng, int n, int m) {
    Edges edges;
    ostringstream trace;
    for (int i = 0; i < m; ++i) {
        int u = rnd(rng, 1, n), v = rnd(rng, 1, n), w = rnd(rng, -3, 3);
        edges.push_back({u, v, w});
        trace << '(' << u << ',' << v << ',' << w << ") ";
    }
    record_case(n, trace.str());
    return edges;
}

// 从源点逐层扩展，不依赖并查集。
vector<bool> component(const vector<vector<int>>& g, int source) {
    vector<bool> seen(g.size());
    if (!source) return seen;
    vector<int> q{source};
    seen[source] = true;
    for (int i = 0; i < ssize(q); ++i)
        for (int v : g[q[i]])
            if (!seen[v]) {
                seen[v] = true;
                q.push_back(v);
            }
    return seen;
}

void test_mst(mt19937_64& rng) {
    int n = rnd(rng, 1, 7), m = rnd(rng, 0, 10);
    auto edges = random_edges(rng, n, m);
    vector<vector<int>> matrix(n + 1, vector<int>(n + 1, LLONG_MAX));
    for (auto [u, v, w] : edges) matrix[u][v] = matrix[v][u] = min(matrix[u][v], w);
    optional<i128> best;
    for (u64 mask = 0; mask < (1ULL << m); ++mask) {
        if (popcount(mask) != n - 1) continue;
        vector<vector<int>> g(n + 1);
        i128 cost = 0;
        for (int i = 0; i < m; ++i) {
            if (!(mask >> i & 1)) continue;
            auto [u, v, w] = edges[i];
            g[u].push_back(v);
            g[v].push_back(u);
            cost += w;
        }
        auto seen = component(g, 1);
        if (ranges::count(seen, true) == n && (!best || cost < *best)) best = cost;
    }
    CHECK(prim(matrix) == best);
    CHECK(boruvka(n, edges) == best);
}

void test_reconstruction(mt19937_64& rng) {
    int n = rnd(rng, 1, 10);
    auto edges = random_edges(rng, n, rnd(rng, 0, 24));
    vector<int> weight(n + 1);
    vector<vector<int>> g(n + 1);
    for (int i = 1; i <= n; ++i) weight[i] = rnd(rng, -3, 3);
    for (auto [u, v, w] : edges) {
        g[u].push_back(v);
        g[v].push_back(u);
    }
    for (bool desc : {false, true}) {
        for (bool point : {false, true}) {
            auto t = point ? KruskalTree(g, weight, desc) : KruskalTree(n, edges, desc);
            for (int limit = -4; limit <= 4; ++limit)
                for (bool strict : {false, true}) {
                    auto ok = [&](int w) {
                        if (w == limit) return !strict;
                        return desc ? w > limit : w < limit;
                    };
                    vector<vector<int>> allowed(n + 1);
                    for (auto [u, v, w] : edges) {
                        if (point ? ok(weight[u]) && ok(weight[v]) : ok(w)) {
                            allowed[u].push_back(v);
                            allowed[v].push_back(u);
                        }
                    }
                    for (int u = 1; u <= n; ++u) {
                        auto seen = component(allowed, !point || ok(weight[u]) ? u : 0);
                        int c = t.component(u, limit, strict);
                        CHECK((c != 0) == seen[u]);
                        for (int v = 1; v <= n; ++v) {
                            CHECK((c && t.h.is_ancestor(c, v)) == seen[v]);
                            int p = t.lca(u, v);
                            bool linked = p && ((!point && u == v) || ok(t.weight[p]));
                            CHECK(linked == seen[v]);
                        }
                    }
                }
        }
    }
}

void test() {
    CHECK(!boruvka(LLONG_MAX, {}));
    // 缩成两个块后没有出边。上轮的权值不能残留为本轮的邻居。
    Edges pairs{{1, 2, 7}, {3, 4, -2}, {4, 3, -2}, {4, 4, LLONG_MIN}};
    CHECK(!boruvka(4, pairs));
    pairs.push_back({2, 4, LLONG_MAX});
    CHECK(boruvka(4, pairs) == (i128)LLONG_MAX + 5);
    CHECK(prim({{}, {0, 0, 1, 9}, {0, 1, 0, 8}, {0, 9, 8, 0}}) == 9);
    CHECK(boruvka(3, {{1, 2, LLONG_MAX}, {2, 3, LLONG_MAX}, {3, 1, LLONG_MAX}}) ==
          (i128)LLONG_MAX * 2);
    {
        int n = 1LL << 15;
        Edges e;
        i128 sum = 0;
        for (int i = 1; i < n; ++i) {
            int w = countr_zero((u64)i);
            e.push_back({i, i + 1, w});
            sum += w;
        }
        CHECK(boruvka(n, e) == sum);
        KruskalTree a(n, e);
        auto& h = a.h;
        for (int u = 1; u <= h.n; ++u) {
            CHECK(h.rev[h.in[u]] == u);
            if (u == h.root) continue;
            int p = h.parent[u];
            CHECK(h.is_ancestor(p, u));
            int w = h.out[u] - h.in[u] + 1;
            if (h.top[u] == u)
                CHECK(2 * w <= h.out[p] - h.in[p]);
            else
                CHECK(h.top[u] == h.top[p] && h.in[u] == h.in[p] + 1);
        }
        CHECK(a.component(1, -1) == 1 && a.weight[a.lca(1, n)] == 14);
    }
    CHECK(prim({}) == 0 && boruvka(0, {}) == 0);
    CHECK(!prim({{}, {0, 0, LLONG_MAX}, {0, LLONG_MAX, 0}}));
    Edges chain{{1, 2, LLONG_MIN}, {2, 3, LLONG_MIN}};
    CHECK(boruvka(3, chain) == static_cast<i128>(LLONG_MIN) * 2);
    CHECK(prim({{},
                {0, 0, LLONG_MIN, 0},
                {0, LLONG_MIN, 0, LLONG_MIN},
                {0, 0, LLONG_MIN, 0}}) == static_cast<i128>(LLONG_MIN) * 2);
    KruskalTree t(4, chain);
    CHECK(!t.lca(1, 4));
    CHECK(t.component(1, LLONG_MIN, true) == 1);
    CHECK(t.component(1, LLONG_MIN) == t.component(3, LLONG_MIN));
    // 第三点激活时连续合并两个块，此时并查集的根不一定是 3。
    vector<vector<int>> g{{}, {3}, {3}, {1, 2, 3, 1}, {}};
    KruskalTree star(g, {0, LLONG_MIN, 3, 7, 3});
    CHECK(!star.component(1, LLONG_MIN, true));
    CHECK(star.component(1, LLONG_MIN) == 1);
    CHECK(star.component(2, 7, true) == 2);
    CHECK(star.lca(1, 2) == 3 && star.component(1, 7) == 3 && !star.lca(3, 4));
    CHECK(star.h.in[3] + 2 == star.h.out[3]);
    KruskalTree empty(0, {}), vacant(vector<vector<int>>{}, {});
    CHECK(empty.h.root == 1 && vacant.h.root == 1);
    stress("prim_boruvka", test_mst);
    stress("kruskal_tree", test_reconstruction);
}
