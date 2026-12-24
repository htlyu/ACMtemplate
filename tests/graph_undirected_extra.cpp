#include "tests/test.hpp"
#include "algo/graph/lowlink.hpp"
#include "algo/graph/block_cut_paths.hpp"
#include "algo/graph/cactus.hpp"

// 枚举按边区分的简单路径。顶点交集、并集分别给出必经点和可用点，
// 边交集为空的可达点对恰在同一个边双内。闭合成环的边并入同一个点双。
static void check_all(mt19937_64& rng) {
    int n = rnd(rng, 1, 7), m = rnd(rng, 0, 12);
    vector<array<int, 2>> e(m);
    vector<array<int, 3>> f(m);
    vector<vector<int>> g(n + 1);
    constexpr i128 inf = i128(1) << 100;
    vector<vector<i128>> d(n + 1, vector<i128>(n + 1, inf));
    vector<vector<u64>> some(n + 1, vector<u64>(n + 1)), all = some, edge = some;
    vector<int> w(n + 1);
    auto weight = [&] {
        int z = rnd(rng, 0, 8);
        return z < 2 ? LLONG_MAX : z == 2 ? LLONG_MIN : z - 5;
    };
    for (int& x : w) x = weight();
    for (int i = 0; i < m; ++i) {
        auto& [u, v] = e[i];
        u = rnd(rng, 1, n);
        v = rnd(rng, 1, n);
        f[i] = {u, v, rng() % 3 ? rnd(rng, 0, 7) : LLONG_MAX};
        if (u == v) continue;
        g[u].push_back(i);
        g[v].push_back(i);
    }
    record_case(n, m, w, f);
    set<u64> cycles;
    for (int s = 1; s <= n; ++s) {
        auto dfs = [&](auto&& self, int u, u64 verts, u64 ids, i128 len) -> void {
            if (!some[s][u]) all[s][u] = verts, edge[s][u] = ids;
            all[s][u] &= verts;
            some[s][u] |= verts;
            edge[s][u] &= ids;
            d[s][u] = min(d[s][u], len);
            for (int i : g[u]) {
                if (ids >> i & 1) continue;
                auto [a, b, c] = f[i];
                int v = a ^ b ^ u;
                if (v == s) cycles.insert(ids | (1ULL << i));
                if (!(verts >> v & 1))
                    self(self, v, verts | (1ULL << v), ids | (1ULL << i), len + c);
            }
        };
        dfs(dfs, s, 1ULL << s, 0, 0);
    }
    vector<u64> block(m);
    for (int i = 0; i < m; ++i)
        if (e[i][0] != e[i][1]) block[i] = 1ULL << i;
    u64 used = 0;
    bool cactus = true;
    for (u64 mask : cycles) {
        if (mask & used) cactus = false;
        used |= mask;
        for (int i = 0; i < m; ++i)
            if (mask >> i & 1) block[i] |= mask;
    }
    for (int k = 0; k < m; ++k)
        for (auto& mask : block)
            if (mask >> k & 1) mask |= block[k];
    {
        Lowlink a(n, e);
        auto plain = a.block_tree(), tree = a.block_tree(true);
        int root = n + ssize(a.blocks);
        CHECK(ssize(plain) == root && ssize(tree) == root + 1 && a.blocks[0].empty());
        vector<u64> got(m), direct(n + 1);
        vector<vector<int>> want(root + 1);
        for (int k = 1; k < ssize(a.blocks); ++k) {
            u64 z = 0;
            set<int> vertices;
            for (int id : a.blocks[k]) {
                CHECK(1 <= id && id <= m && !(z >> (id - 1) & 1));
                z |= 1ULL << (id - 1);
                for (int u : e[id - 1]) vertices.insert(u);
            }
            CHECK(z != 0);
            for (int id : a.blocks[k]) {
                CHECK(!got[id - 1]);
                got[id - 1] = z;
            }
            for (int u : vertices) want[u].push_back(n + k), want[n + k].push_back(u);
        }
        CHECK(got == block);
        for (int i = 0; i < m; ++i) {
            auto [u, v] = a.orientation[i + 1];
            auto [x, y] = e[i];
            CHECK((x == u && y == v) || (x == v && y == u));
            CHECK(a.bridge[i + 1] == (x != y && !(used >> i & 1)));
            direct[u] |= 1ULL << v;
        }
        for (int i = 1; i <= n; ++i) direct[i] |= 1ULL << i;
        for (int k = 1; k <= n; ++k)
            for (auto& row : direct)
                if (row >> k & 1) row |= direct[k];
        vector<bool> cut(n + 1);
        vector<int> roots;
        set<int> comps;
        for (int i = 1; i <= n; ++i) {
            bool first = true;
            comps.insert(a.component[i]);
            for (int j = 1; j <= n; ++j) {
                if (i > j && some[i][j]) first = false;
                bool same = some[i][j] && !edge[i][j];
                CHECK(same == (a.component[i] == a.component[j]));
                CHECK(same == ((direct[i] >> j & 1) && (direct[j] >> i & 1)));
                for (int k = 1; k <= n; ++k)
                    if (k != i && k != j && (all[i][j] >> k & 1)) cut[k] = true;
            }
            if (first) roots.push_back(i);
        }
        CHECK(roots == a.roots && ssize(comps) == a.count);
        for (int i = 1; i <= n; ++i) CHECK(cut[i] == bool(a.cut[i]));
        for (int i = 1; i < root; ++i) {
            ranges::sort(plain[i]);
            CHECK(plain[i] == want[i]);
        }
        for (int s : roots) want[root].push_back(s), want[s].push_back(root);
        for (int i = 1; i <= root; ++i) {
            ranges::sort(tree[i]);
            CHECK(tree[i] == want[i]);
        }
    }
    {
        bool valid = true;
        try {
            Cactus a(n, f);
            for (int i = 1; i <= n; ++i)
                for (int j = 1; j <= n; ++j)
                    CHECK(a.distance(i, j) == (some[i][j] ? d[i][j] : -1));
        } catch (const invalid_argument&) {
            valid = false;
        }
        CHECK(valid == cactus);
    }
    vector<pair<int, int>> changes;
    for (int i = 1; i <= n; ++i) changes.emplace_back(i, weight());
    shuffle(changes.begin(), changes.end(), rng);
    record_case(changes);
    {
        BlockCutPaths a(w, e);
        auto val = w;
        auto check = [&] {
            for (int i = 1; i <= n; ++i)
                for (int j = 1; j <= n; ++j) {
                    optional<int> best;
                    for (int k = 1; k <= n; ++k)
                        if (some[i][j] >> k & 1)
                            best = min(best.value_or(LLONG_MAX), val[k]);
                    CHECK(a.mandatory(i, j) == popcount(all[i][j]));
                    CHECK(a.minimum(i, j) == best);
                }
        };
        check();
        for (auto [u, x] : changes) {
            a.set(u, x);
            val[u] = x;
            check();
        }
    }
}

void test() {
    BlockCutPaths empty({0}, {});
    CHECK(empty.n == 0);
    // 两个三角共用 3，另有一条重边和孤点。查同点不能顺手引入整块。
    BlockCutPaths p(
        {0, -12, 8, 9, 30, 20, 7, -91},
        {{1, 2}, {2, 3}, {3, 1}, {3, 4}, {4, 5}, {5, 3}, {5, 6}, {5, 6}, {3, 3}});
    CHECK(p.mandatory(2, 6) == 4 && p.minimum(2, 6) == -12);
    CHECK(p.mandatory(3, 3) == 1 && p.minimum(3, 3) == 9);
    CHECK(p.mandatory(1, 7) == 0 && !p.minimum(1, 7));
    p.set(3, LLONG_MIN);
    CHECK(p.minimum(4, 5) == LLONG_MIN && p.minimum(5, 6) == 7);
    CHECK(p.minimum(7, 7) == -91);
    CHECK(Lowlink(0, {}).block_tree(true).size() == 2);
    // 续环的 3 先于 4 访问，不能固定选择先序较晚端。桥下两点也可能共用入口。
    Cactus pivot(
        7,
        {{2, 4, 0}, {2, 3, 1}, {3, 1, 1}, {1, 2, 10}, {4, 5, 1}, {5, 6, 1}, {3, 7, 2}});
    CHECK(pivot.distance(3, 4) == 1 && pivot.distance(4, 3) == 1);
    CHECK(pivot.distance(6, 5) == 1 && pivot.distance(6, 7) == 5);
    bool parallel = false;
    try {
        Cactus bad(2, {{1, 2, 0}, {2, 1, 0}, {1, 2, 0}});
    } catch (const invalid_argument&) {
        parallel = true;
    }
    CHECK(parallel);
    Cactus isolated(1, {{1, 1, LLONG_MAX}});
    CHECK(isolated.distance(1, 1) == 0);
    Cactus nested(7, {{1, 2, 0},
                      {2, 3, 0},
                      {3, 1, 0},
                      {2, 4, 2},
                      {2, 5, 8},
                      {4, 5, 3},
                      {3, 6, LLONG_MAX},
                      {6, 7, LLONG_MAX},
                      {7, 3, 0}});
    CHECK(nested.distance(5, 3) == 5);
    CHECK(nested.distance(4, 6) == (i128)LLONG_MAX + 2);
    // 割点 2 是下层环顶，同时在上层环上。两种身份的环坐标不能相互覆盖。
    for (int w : {0, 1}) {
        bool rejected = false;
        try {
            Cactus bad(4, {{1, 2, w}, {2, 3, w}, {3, 4, w}, {4, 1, w}, {1, 3, w}});
        } catch (const invalid_argument&) {
            rejected = true;
        }
        CHECK(rejected);
    }

    stress("graph_undirected_paths", check_all);
}
