#include "tests/test.hpp"
#include "algo/graph/distances.hpp"
#include "algo/graph/replacement_paths.hpp"
#include "algo/graph/segment_graph.hpp"
#include "algo/graph/sparse_graph.hpp"
using Edges = vector<array<int, 3>>;
using Ranges = vector<array<int, 5>>;

static void paths(int n, const Edges& edges, int s, int t) {
    // 直接枚举每条简单路，分开统计是否真正经过修改边。
    int m = edges.size();
    vector<i128> miss(m, graph_inf), use(m, graph_inf);
    auto dfs = [&](auto&& dfs, int u, i128 cost, u64 vis, u64 taken) -> void {
        if (u == t) {
            for (int i = 0; i < m; ++i) {
                if ((taken >> i) & 1)
                    use[i] = min(use[i], cost - edges[i][2]);
                else
                    miss[i] = min(miss[i], cost);
            }
            return;
        }
        for (int i = 0; i < m; ++i) {
            auto [x, y, w] = edges[i];
            if (y == u) swap(x, y);
            if (x == u && !(vis >> y & 1))
                dfs(dfs, y, cost + w, vis | (1ULL << y), taken | (1ULL << i));
        }
    };
    dfs(dfs, s, 0, 1ULL << s, 0);
    auto check = [&](const auto& p) {
        for (int i = 0; i < m; ++i) {
            CHECK(p.query(i + 1) == miss[i]);
            for (int w : {0LL, 1LL, 17LL, edges[i][2], graph_inf - 1, graph_inf})
                CHECK(p.query(i + 1, w) == min(miss[i], use[i] + w));
        }
    };
    check(ReplacementPaths(n, edges, s, t));
}

static void range_paths(int n, const Ranges& edges, int s) {
    vector<i128> d(n + 1, graph_inf);
    d[s] = 0;
    for (int it = 1; it < n; ++it) {
        auto f = d;
        for (auto [l, r, a, b, w] : edges) {
            i128 best = *min_element(d.begin() + l, d.begin() + r + 1);
            for (int v = a; v <= b; ++v) f[v] = min(f[v], best + w);
        }
        d = move(f);
    }
    auto check = [&](auto g) {
        for (auto [l, r, a, b, w] : edges) g.add(l, r, a, b, w);
        auto ans = distances(g.g, s);
        for (int i = 1; i <= n; ++i) {
            if (ans[i] != d[i]) record_case(typeid(g).name(), i, ans[i], (int)d[i]);
            CHECK(ans[i] == d[i]);
        }
    };
    check(SegmentGraph(n));
    check(SparseGraph(n));
}
void test() {
    auto added = [](auto graph, int l, int r, int a, int b) {
        auto arcs = [&] {
            int c = 0;
            for (const auto& e : graph.g) c += ssize(e);
            return c;
        };
        int before = arcs();
        graph.add(l, r, a, b, 7);
        return arcs() - before;
    };
    CHECK(added(SegmentGraph(5), 1, 5, 1, 5) == 1);
    CHECK(added(SparseGraph(9), 2, 9, 1, 1) == 2);
    range_paths(5, {{1, 5, 1, 5, 2}}, 2);
    range_paths(9, {{2, 9, 1, 1, 2}}, 8);
    // 同一条边的两种端点次序，原最短路溢出时也要计算降权答案。
    int M = graph_inf;
    paths(4, {{1, 4, M - 5}, {1, 2, 10}, {3, 4, 20}, {2, 3, M - 1}}, 1, 4);
    paths(3, {{1, 2, M}, {2, 3, 0}}, 1, 3);
    for (int n : {1, 2, 3, 4, 7, 8, 9, 15, 16, 17, 31, 32, 33, 63, 64, 65}) {
        SegmentGraph g(n);
        auto z = g.g.size();
        g.add(2, 1, 1, n, 3);
        g.add(1, n, 2, 1, 3);
        CHECK(g.g.size() == z);
        Ranges e;
        for (int k = 1; k <= n; k *= 2) e.push_back({1, k, n - k + 1, n, k});
        range_paths(n, e, 1);
    }
    paths(4, {{1, 4, M - 5}, {1, 2, 10}, {3, 4, 20}, {3, 2, M - 1}}, 1, 4);
    paths(3, {{1, 2, M - 1}, {2, 3, 10}}, 1, 3);
    paths(6,
          {{2, 3, 0},
           {4, 3, 0},
           {4, 2, 0},
           {1, 2, 1},
           {2, 1, 1},
           {1, 3, 1},
           {2, 6, 3},
           {6, 3, 3},
           {5, 5, 0}},
          1, 6);
    stress("single_change", [&](mt19937_64& rng) {
        int n = rnd(rng, 1, 7), m = rnd(rng, 0, 14), s = rnd(rng, 1, n),
            t = rnd(rng, 1, n);
        Edges e;
        while (m--) {
            int u = rnd(rng, 1, n), v = rnd(rng, 1, n), w = rnd(rng, 0, 5);
            if (rng() % 3 == 0) w = graph_inf - w;
            e.push_back({u, v, w});
        }
        record_case(n, s, t, e);
        paths(n, e, s, t);
    });
    stress("range_shortest", [&](mt19937_64& rng) {
        int n = rnd(rng, 1, 24), m = rnd(rng, 0, 25), s = rnd(rng, 1, n);
        Ranges e;
        while (m--) {
            int l = rnd(rng, 1, n), r = rnd(rng, l, n), a = rnd(rng, 1, n),
                b = rnd(rng, a, n), w = rnd(rng, 0, 9);
            if (rng() % 5 == 0) w = graph_inf - w;
            e.push_back({l, r, a, b, w});
        }
        record_case(n, s, e);
        range_paths(n, e, s);
    });
}
