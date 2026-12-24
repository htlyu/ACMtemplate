#include "tests/test.hpp"
#include "algo/graph/topological_sort.hpp"
#include "algo/graph/euler_path.hpp"
#include "algo/graph/triangles.hpp"
using Edges = vector<array<int, 2>>;
using Graph = vector<vector<int>>;

static void check_tops(mt19937_64& rng) {
    int n = rnd(rng, 0, 7), m = n ? rnd(rng, 0, 2 * n + 7) : 0;
    Graph g(n + 1);
    vector<int> p(n), pos(n + 1);
    iota(p.begin(), p.end(), 1LL);
    shuffle(p.begin(), p.end(), rng);
    bool dag = rng() & 1;
    for (int i = 0; i < m; ++i) {
        int x = rnd(rng, 0, n - 1), y = rnd(rng, 0, n - 1);
        if (dag && x == y) continue;
        if (dag && x > y) swap(x, y);
        g[p[x]].push_back(p[y]);
    }
    record_case(g);
    iota(p.begin(), p.end(), 1LL);
    optional<vector<int>> small, large, early;
    vector<int> first;
    auto valid = [&](const vector<int>& a) {
        if (ssize(a) != n) return false;
        ranges::fill(pos, -1);
        for (int i = 0; i < n; ++i) {
            int u = a[i];
            if (u < 1 || u > n || pos[u] != -1) return false;
            pos[u] = i;
        }
        for (int u = 1; u <= n; ++u)
            for (int v : g[u])
                if (pos[u] >= pos[v]) return false;
        return true;
    };
    do
        if (valid(p)) {
            if (!small) small = p;
            large = p;
            if (!early || pos < first) early = p, first = pos;
        }
    while (next_permutation(p.begin(), p.end()));
    auto check = [&]<class O>(auto solve, O) {
        auto one = solve(g, O::Any);
        CHECK(one.has_value() == small.has_value());
        if (one) CHECK(valid(*one));
        CHECK(solve(g, O::Smallest) == small);
        CHECK(solve(g, O::Largest) == large);
        CHECK(solve(g, O::Early) == early);
    };
    check(topological_sort, TopologicalOrder{});
}
static void check_euler(mt19937_64& rng) {
    int n = rnd(rng, 1, 7), m = rnd(rng, 0, 10);
    Edges e(m);
    bool walk = rng() & 1;
    int first = rnd(rng, 1, n), u = first;
    for (auto& [x, y] : e) {
        x = walk ? u : rnd(rng, 1, n);
        u = y = rnd(rng, 1, n);
    }
    if (walk && m && (rng() & 1)) e.back()[1] = first;
    shuffle(e.begin(), e.end(), rng);
    record_case(n, e);
    for (bool directed : {false, true}) {
        // dp[mask][v] 表示可从哪些起点出发，恰用 mask 的边到达 v。
        vector<array<unsigned, 8>> dp(1LL << m);
        for (int x = 1; x <= n; ++x) dp[0][x] = 1u << x;
        for (int mask = 0; mask < (1LL << m); ++mask)
            for (int j = 0; j < m; ++j)
                if (!(mask >> j & 1)) {
                    auto [x, y] = e[j];
                    auto& to = dp[mask | (1LL << j)];
                    to[y] |= dp[mask][x];
                    if (!directed) to[x] |= dp[mask][y];
                }
        for (bool circuit : {false, true}) {
            bool exists = false;
            for (int v = 1; v <= n; ++v)
                exists |= circuit ? dp.back()[v] >> v & 1 : dp.back()[v] != 0;
            auto check = [&](auto solve) {
                auto a = solve(n, e, directed, circuit);
                CHECK(a.has_value() == exists);
                if (!a) return;
                CHECK(ssize(a->vertices) == m + 1 && ssize(a->edges) == m);
                if (circuit) CHECK(a->vertices.front() == a->vertices.back());
                int used = 0;
                for (int i = 0; i < m; ++i) {
                    int id = a->edges[i];
                    CHECK(1 <= abs(id) && abs(id) <= m && (!directed || id > 0));
                    auto [x, y] = e[abs(id) - 1];
                    if (id < 0) swap(x, y);
                    CHECK(a->vertices[i] == x && a->vertices[i + 1] == y);
                    used |= 1LL << (abs(id) - 1);
                }
                CHECK(used == (1LL << m) - 1);
            };
            check(euler_path);
        }
    }
}
static void check_triangles(mt19937_64& rng) {
    int n = rnd(rng, 1, 30), m = rnd(rng, 0, 10 * n);
    Edges e;
    for (int i = 0; i < m; ++i) {
        int x = rnd(rng, 1, n), y = rnd(rng, 1, n);
        e.push_back({x, y});
        if (rng() % 4 == 0) e.push_back({y, x});
    }
    shuffle(e.begin(), e.end(), rng);
    record_case(n, e);
    vector<vector<char>> g(n + 1, vector<char>(n + 1));
    for (auto [u, v] : e) g[u][v] = g[v][u] = true;
    int t = 0;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j < i; ++j)
            for (int k = 1; k < j; ++k) t += g[i][j] && g[j][k] && g[k][i];
    CHECK(count_triangles(n, e) == t);
}
void test() {
    CHECK(euler_path(0, {})->vertices.empty());
    CHECK(count_triangles(0, {}) == 0);
    CHECK(topological_sort({})->empty());
    stress("walks_topological", check_tops);
    stress("walks_euler", check_euler);
    stress("walks_triangles", check_triangles);
}
