#include "tests/test.hpp"
#include "algo/graph/weighted_arc.hpp"
#include "algo/graph/radix_heap.hpp"
#include "algo/graph/distances.hpp"
#include "algo/graph/weighted_graph.hpp"
#include "algo/graph/dense_dijkstra.hpp"
#include "algo/graph/dijkstra.hpp"
#include "algo/graph/layered_paths.hpp"

using E = vector<array<int, 3>>;
using Matrix = vector<vector<int>>;
constexpr i128 inf = static_cast<i128>(1) << 120;

// 枚举可达点的入树边集，只沿最短路紧边传播，不依赖出队次序。
static i128 best_tree(const E& e, const vector<int>& d, int s) {
    int n = ssize(d) - 1, m = e.size(), r = 0;
    for (int i = 1; i <= n; ++i) r += d[i] < graph_inf;
    i128 best = inf;
    for (int mask = 0; mask < 1LL << m; ++mask) {
        if (popcount((u64)mask) != r - 1) continue;
        int seen = 1LL << s;
        i128 sum = 0;
        for (int j = 0; j < m; ++j)
            if (mask >> j & 1) sum += e[j][2];
        if (sum >= best) continue;
        for (int i = 1; i < r; ++i) {
            int old = seen;
            for (int j = 0; j < m; ++j)
                if (mask >> j & 1) {
                    auto [u, v, w] = e[j];
                    for (int t = 0; t < 2; ++t) {
                        if (d[v] != graph_inf && (seen >> u & 1) &&
                            (i128)d[u] + w == d[v])
                            seen |= 1LL << v;
                        swap(u, v);
                    }
                }
            if (old == seen) break;
        }
        if (popcount((u64)seen) == r) best = sum;
    }
    return best;
}
static vector<int> reference(int n, int s, const E& e, int k, bool both) {
    // 双缓冲限制路径边数，每个非负最优解均可化为简单路径。
    k = min(k, n - 1);
    vector<vector<i128>> d(k + 1, vector<i128>(n + 1, inf));
    for (auto& a : d) a[s] = 0;
    for (int i = 1; i < n; ++i) {
        auto last = d;
        for (int j = 0; j <= k; ++j)
            for (auto [u, v, w] : e) {
                for (int a = 0; a <= both; ++a) {
                    d[j][v] = min(d[j][v], last[j][u] + w);
                    if (j) d[j][v] = min(d[j][v], last[j - 1][u]);
                    swap(u, v);
                }
            }
        if (last == d) break;
    }
    vector<int> ans(n + 1, graph_inf);
    for (int i = 1; i <= n; ++i)
        if (d[k][i] < graph_inf) ans[i] = d[k][i];
    return ans;
}
static void inspect(int n, const E& e, int s, int k, bool both) {
    record_case(n, s, k, both, e);
    Matrix a(n + 1, vector<int>(n + 1, graph_inf));
    vector<E> rows(n + 1);
    int index = 0;
    for (auto [u, v, w] : e) {
        ++index;
        for (int j = 0; j <= both; ++j) {
            a[u][v] = min(a[u][v], w);
            rows[u].push_back({v, w, index});
            swap(u, v);
        }
    }
    auto graph = [&](const auto& g) {
        CHECK(ssize(g) == n + 1);
        for (int u = 0; u <= n; ++u) {
            E row;
            for (auto [v, w, i] : g[u]) row.push_back({v, w, i});
            CHECK(row == rows[u]);
        }
    };
    auto g = weighted_graph(n, e, both);
    graph(g);
    auto d = reference(n, s, e, 0, both), f = reference(n, s, e, k, both);
    i128 best = both ? best_tree(e, d, s) : inf;
    auto check = [&](const auto& p) {
        CHECK(p.dist == d);
        CHECK(ssize(p.parent) == n + 1 && ssize(p.edge) == n + 1);
        CHECK(!p.parent[s] && !p.edge[s]);
        vector<char> seen(n + 1);
        int last = 0;
        i128 cost = 0;
        for (int u : p.order) {
            CHECK(1 <= u && u <= n && !seen[u] && last <= p.dist[u]);
            last = d[u];
            if (u != s) {
                int id = p.edge[u], v = p.parent[u];
                CHECK(1 <= id && id <= ssize(e) && 1 <= v && v <= n && seen[v]);
                auto [x, y, w] = e[id - 1];
                if (both && x != v) swap(x, y);
                CHECK(x == v && y == u && (i128)d[v] + w == d[u]);
                cost += w;
            }
            seen[u] = 1;
        }
        for (int u = 0; u <= n; ++u) {
            CHECK(seen[u] == (d[u] != graph_inf));
            if (!seen[u]) CHECK(!p.parent[u] && !p.edge[u]);
        }
        if (both) CHECK(cost == best);
    };
    check(dijkstra(g, s));
    CHECK(dense_dijkstra(a, s) == d);
    CHECK(free_edge_paths(g, s, k) == f);
    CHECK(distances(g, s) == d);
}
static void heap_test() {
    constexpr int n = 49;
    vector<int> d(n + 1);
    RadixHeap q(d);
    for (int seed = 20261224; seed < 20261224 + 1000; ++seed) {
        testing::details.str("");
        record_case(seed);
        mt19937_64 rng(seed);
        vector<int> time(n + 1);
        set<array<int, 3>> oracle;
        int last = 0;
        auto pop = [&]() {
            auto [x, t, u] = *oracle.begin();
            oracle.erase(oracle.begin());
            CHECK(q.pop() == u && q.last == (u64)x && d[u] == x);
            time[u] = -1;
            last = x;
        };
        for (int t = 1; t <= 500; ++t) {
            if (!oracle.empty() && rng() % 8 == 0) {
                pop();
                continue;
            }
            int u = rng() % n + 1;
            if (time[u] < 0) continue;
            int limit = graph_inf - 1;
            if (time[u]) {
                CHECK(oracle.erase({d[u], -time[u], u}));
                limit = d[u];
            }
            int x = last + rng() % (limit - last + 1);
            if (rng() % 4 == 0)
                x = last;
            else if (rng() % 3 == 0)
                x = limit;
            q.push(u, x);
            oracle.insert({x, -t, u});
            time[u] = t;
        }
        while (!oracle.empty()) pop();
        CHECK(!q.pop() && !q.last);
    }
}
void test() {
    heap_test();
    CHECK(distances({}, 0).empty());
    inspect(3, {{1, 2, 1}, {2, 3, 1}}, 1, 1, false);
    inspect(4, {{1, 2, 2}, {1, 3, 2}, {1, 4, 1}, {4, 2, 1}, {2, 3, 0}}, 1, 0, true);
    {
        int n = 80000;
        WeightedGraph g(n + 1);
        for (int i = 1; i < n; ++i) g[i].push_back({i + 1, 1});
        for (int k : {n - 5, n - 2, n - 1, LLONG_MAX}) {
            auto d = free_edge_paths(g, 1, k);
            for (int i = 1; i <= n; ++i) CHECK(d[i] == max(0LL, i - 1 - k));
        }
    }

    CHECK(weighted_graph(0, {}, true).size() == 1);
    CHECK(dense_dijkstra({}, 0).empty());
    CHECK(dijkstra({}, 0).dist.empty());
    CHECK(free_edge_paths({}, 0, LLONG_MAX).empty());
    CHECK(free_edge_paths(WeightedGraph(1), 0, LLONG_MAX) == vector<int>{graph_inf});
    CHECK(dijkstra(WeightedGraph(1), 0).dist == vector<int>{graph_inf});
    CHECK(dense_dijkstra(Matrix(1), 0) == vector<int>{graph_inf});
    CHECK(weighted_graph(1, {{1, 1, LLONG_MIN}})[1][0].weight == LLONG_MIN);
    inspect(1, {}, 1, LLONG_MAX, true);
    // 两个真实源点通过超级源点起步，四条到零权块的边必须只留最轻者。
    for (int i = 4; i <= 62; ++i) {
        int x = (1LL << i) - 1;
        E edges = {{1, 2, 0},     {1, 3, 0},     {2, 4, x}, {2, 5, 3},
                   {5, 6, x - 3}, {3, 7, x - 1}, {7, 8, 1}, {8, 6, 0},
                   {6, 4, 0},     {4, 4, 0},     {4, 6, x}, {3, 4, x}};
        inspect(9, edges, 1, 1, true);
        std::reverse(edges.begin(), edges.end());
        inspect(9, edges, 1, LLONG_MAX, true);
    }
    inspect(
        5,
        {{1, 2, LLONG_MAX - 1}, {2, 3, 2}, {3, 4, LLONG_MAX - 1}, {1, 1, 0}, {4, 5, 0}},
        1, 2, false);
    inspect(5, {{1, 2, LLONG_MAX - 1}, {2, 3, 1}, {3, 4, 0}, {4, 5, LLONG_MAX}}, 1, 2,
            true);
    inspect(8,
            {{1, 2, 50},
             {1, 3, 8},
             {3, 4, 42},
             {4, 2, 0},
             {2, 5, 0},
             {5, 4, 0},
             {5, 6, 0},
             {6, 7, 1}},
            1, 1, false);

    // 四点完全图每条边缺失、零、一、二四态。
    for (int code = 0; code < 4096; ++code) {
        E e;
        int x = code;
        for (int u = 1; u <= 4; ++u)
            for (int v = u + 1; v <= 4; ++v, x /= 4)
                if (x % 4) e.push_back({u, v, x % 4 - 1});
        for (int s = 1; s <= 4; ++s) inspect(4, e, s, code % 4, true);
        testing::details.str("");
    }

    stress("graph_weight", [](mt19937_64& rng) {
        int n = rnd(rng, 1, 9), m = rnd(rng, 0, 12), s = rnd(rng, 1, n);
        int k = rnd(rng, 0, n + 2);
        E e;
        for (int i = 0; i < m; ++i) {
            int u = rnd(rng, 1, n), v = rnd(rng, 1, n);
            int w = rnd(rng, 0, 5);
            if (rng() % 4 == 0) w = LLONG_MAX - w;
            if (rng() % 7 == 0) w = (1LL << (rng() % 63)) - 1;
            if (rng() % 3 == 0) w = 0;
            e.push_back({u, v, w});
        }
        inspect(n, e, s, k, true);
        inspect(n, e, s, k, false);
    });
}
