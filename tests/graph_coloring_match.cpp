#include "tests/test.hpp"
#include "algo/graph/bipartite_coloring.hpp"
#include "algo/graph/dag_cover.hpp"
using Edges = vector<array<int, 2>>;
static void coloring(mt19937_64& rng) {
    int n = rnd(rng, 0, 9);
    bool good = rng() % 2;
    vector<int> bit(n + 1);
    for (int& x : bit) x = rng() % 2;
    Edges e;
    if (n)
        for (int i = rnd(rng, 0, 30); i; --i) {
            int u = rnd(rng, 1, n), v = rnd(rng, 1, n);
            if (!good || bit[u] != bit[v]) e.push_back({u, v});
        }
    record_case(n, e);
    optional<vector<int>> want;
    for (int s = 0; s < (1LL << n); ++s) {
        bool valid = true;
        auto c = [&](int i) { return 1 + (s >> (n - i) & 1); };
        for (auto [u, v] : e)
            if (c(u) == c(v)) {
                valid = false;
                break;
            }
        if (valid) {
            want.emplace(n + 1);
            for (int i = 1; i <= n; ++i) (*want)[i] = c(i);
            break;
        }
    }
    auto run = [&](auto solve) {
        auto ans = solve(n, e);
        CHECK(ans == want);
    };
    run(bipartite_coloring);
}
static void cardinality(mt19937_64& rng) {
    int n = rnd(rng, 0, 10), m = rnd(rng, 0, 12);
    Edges e;
    vector<u64> adj(n + 1);
    if (n && m)
        for (int i = rnd(rng, 0, 50); i; --i) {
            int u = rnd(rng, 1, n), v = rnd(rng, 1, m);
            e.push_back({u, v});
            adj[u] |= 1ULL << v;
        }
    record_case(n, m, e);
    // 枚举留在点覆盖外的左点，右侧必须取其全部邻居。
    int best = n;
    vector<u64> nbr(1LL << n);
    for (u64 s = 1; s < (1ULL << n); ++s) {
        nbr[s] = nbr[s & (s - 1)] | adj[1 + countr_zero(s)];
        best = min(best, n - popcount(s) + popcount(nbr[s]));
    }
    auto run = [&]<class Matcher>() {
        Matcher a(n, m, e);
        CHECK(a.size == best && ssize(a.left) == n + 1 && ssize(a.right) == m + 1);
        int used = 0;
        for (int u = 1; u <= n; ++u)
            if (int v = a.left[u]) {
                CHECK(1 <= v && v <= m && (adj[u] >> v & 1) && a.right[v] == u);
                ++used;
            }
        for (int v = 1; v <= m; ++v)
            if (int u = a.right[v]) CHECK(1 <= u && u <= n && a.left[u] == v);
        CHECK(used == best);
    };
    run.template operator()<BipartiteMatching>();
}
static void disjoint(mt19937_64& rng) {
    int n = rnd(rng, 0, 8);
    vector<int> p(n), pred(n);
    iota(p.begin(), p.end(), 0LL);
    shuffle(p.begin(), p.end(), rng);
    Edges e;
    for (int i = 0; i < n; ++i)
        for (int j = i + 1; j < n; ++j)
            if (rng() % 2) {
                pred[p[j]] |= 1LL << p[i];
                e.push_back({p[i] + 1, p[j] + 1});
                if (rng() % 4 == 0) e.push_back(e.back());
            }
    shuffle(e.begin(), e.end(), rng);
    record_case(n, e);
    // 枚举可以恰由一条路径覆盖的子集，再作子集划分。
    vector<int> end(1LL << n), dp(1LL << n, n);
    dp[0] = 0;
    for (int s = 1; s < (1LL << n); ++s) {
        for (int i = 0; i < n; ++i)
            if (s >> i & 1) {
                int t = s ^ (1LL << i);
                if (!t || (end[t] & pred[i])) end[s] |= 1LL << i;
            }
        for (int t = s; t; t = (t - 1) & s)
            if (end[t]) dp[s] = min(dp[s], 1 + dp[s ^ t]);
    }
    auto run = [&](auto solve) {
        auto paths = solve(n, e);
        CHECK(ssize(paths) == dp.back());
        int mask = 0;
        for (auto& a : paths) {
            CHECK(!a.empty());
            int last = 0;
            for (int u : a) {
                CHECK(1 <= u && u <= n && !(mask >> (u - 1) & 1));
                CHECK(!last || (pred[u - 1] & last));
                mask |= last = 1LL << (u - 1);
            }
        }
        CHECK(mask + 1 == (1LL << n));
    };
    run(path_cover);
}
void test() {
    stress("bipartite_canonical", coloring);
    stress("matching_min_cover", cardinality);
    stress("dag_set_partitions", disjoint);
}
