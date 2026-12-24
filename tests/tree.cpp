#include "tests/test.hpp"
#include "algo/tree/hld.hpp"
#include "algo/tree/cartesian_tree.hpp"
#include "algo/tree/lca_rmq.hpp"
#include "algo/tree/subtree_modes.hpp"
#include "algo/tree/tree_hash.hpp"

using Tree = vector<vector<int>>;

Tree random_tree(mt19937_64& rng, int n) {
    vector<int> perm(n);
    iota(perm.begin(), perm.end(), 1LL);
    shuffle(perm.begin(), perm.end(), rng);
    Tree g(n + 1);
    ostringstream trace;
    for (int i = 1; i < n; ++i) {
        int u = perm[i], v = perm[rnd(rng, 0, i - 1)];
        g[u].push_back(v);
        g[v].push_back(u);
        trace << u << '-' << v << ' ';
    }
    record_case(n, trace.str());
    return g;
}

void test_hld(mt19937_64& rng) {
    int n = rnd(rng, 1, 30), root = rnd(rng, 1, n);
    auto g = random_tree(rng, n);
    Hld h(g, root);
    LcaRmq rmq(h), direct(g, root);
    vector<vector<int>> path(n + 1);
    auto dfs = [&](auto&& self, int u, int p) -> void {
        path[u] = path[p];
        path[u].push_back(u);
        for (int v : g[u])
            if (v != p) self(self, v, u);
    };
    dfs(dfs, root, 0);
    for (int u = 1; u <= n; ++u) {
        CHECK(h.rev[h.in[u]] == u);
        CHECK(h.depth[u] == ssize(path[u]) - 1);
        CHECK(!h.kth_ancestor(u, -1) && !h.kth_ancestor(u, LLONG_MAX));
        for (int k = 0; k <= ssize(path[u]); ++k) {
            int idx = ssize(path[u]) - 1 - k;
            CHECK(h.kth_ancestor(u, k) == (idx < 0 ? 0 : path[u][idx]));
            auto ok = [&](int v) { return h.depth[v] >= k; };
            CHECK(h.highest_ancestor(u, ok) == (k < ssize(path[u]) ? path[u][k] : 0));
        }
        int count = 0;
        for (int v = 1; v <= n; ++v) {
            auto [a, b] = ranges::mismatch(path[u], path[v]);
            int lca = *prev(a);
            CHECK(h.lca(u, v) == lca);
            CHECK(rmq.lca(u, v) == lca);
            CHECK(direct.lca(u, v) == lca);
            CHECK(h.is_ancestor(u, v) == (lca == u));
            count += lca == u;
            vector<int> want(a, path[u].end());
            want.insert(want.end(), b, path[v].end());
            for (bool edges : {true, false}) {
                if (!edges) want.push_back(lca);
                vector<int> got;
                int common = h.path(
                    u, v,
                    [&](int l, int r) {
                        CHECK(1 <= l && l <= r && r <= n);
                        for (int i = l; i <= r; ++i) got.push_back(h.rev[i]);
                    },
                    edges);
                CHECK(common == lca);
                sort(want.begin(), want.end());
                sort(got.begin(), got.end());
                CHECK(got == want);
            }
        }
        CHECK(h.out[u] == h.in[u] + count - 1 && h.size[u] == count);
        CHECK((count == 1) == (h.heavy[u] == 0));
        for (int v : g[u]) {
            if (v == h.parent[u]) continue;
            CHECK(h.size[v] <= h.size[h.heavy[u]]);
            CHECK((h.top[u] == h.top[v]) == (v == h.heavy[u]));
        }
    }
}

void test_modes(mt19937_64& rng) {
    int n = rnd(rng, 1, 40);
    auto g = random_tree(rng, n);
    int root = rnd(rng, 1, n);
    vector<int> color(n + 1);
    for (int u = 1; u <= n; ++u) color[u] = rnd(rng, -5, 5);
    color[root] = LLONG_MIN;
    if (n >= 3) color[1] = LLONG_MAX, color[2] = LLONG_MAX - 1;
    auto got = subtree_modes(Hld(g, root), color);
    auto dfs = [&](auto&& self, int u, int p) -> map<int, int> {
        map<int, int> freq{{color[u], 1}};
        for (int v : g[u])
            if (v != p)
                for (auto [c, k] : self(self, v, u)) freq[c] += k;
        int best = 0;
        for (auto [c, k] : freq) best = max(best, k);
        i128 sum = 0;
        for (auto [c, k] : freq)
            if (k == best) sum += c;
        CHECK(got[u] == sum);
        return freq;
    };
    dfs(dfs, root, 0);
}

void test_hash(mt19937_64& rng) {
    int n = rnd(rng, 1, 20);
    auto g = random_tree(rng, n);
    TreeHash t(g);
    auto count = t.distinct_subtrees();
    map<string, u64> by_shape;
    map<u64, string> by_value;
    set<string> distinct;
    auto canon = [&](auto&& self, int u, int p) -> string {
        vector<string> child;
        for (int v : g[u])
            if (v != p) child.push_back(self(self, v, u));
        sort(child.begin(), child.end());
        string s = "(";
        for (auto& v : child) s += v;
        s.push_back(')');
        distinct.insert(s);
        return s;
    };
    for (int u = 1; u <= n; ++u) {
        distinct.clear();
        string s = canon(canon, u, 0);
        CHECK(count[u] == ssize(distinct));
        CHECK(by_shape.emplace(s, t.all[u]).first->second == t.all[u]);
        CHECK(by_value.emplace(t.all[u], s).first->second == s);
    }
    int x = rnd(rng, 1, n);
    g.push_back({x});
    g[x].push_back(n + 1);
    TreeHash bigger(g);
    for (int u = 1; u <= n + 1; ++u) {
        if (g[u].size() != 1) continue;
        int p = g[u].front();
        u64 removed = bigger.all[p] - TreeHash::mix(1);
        CHECK(by_value.contains(removed) == by_shape.contains(canon(canon, p, u)));
    }
}

void test_cartesian(mt19937_64& rng) {
    int n = rnd(rng, 0, 60);
    vector<int> a(n + 1);
    for (int i = 1; i <= n; ++i) a[i] = rnd(rng, -5, 5);
    CartesianTree tree(a);
    auto check = [&](auto&& self, int u, int l, int r) -> void {
        if (l > r) {
            CHECK(!u);
            return;
        }
        int best = l;
        for (int i = l + 1; i <= r; ++i)
            if (a[i] > a[best]) best = i;
        CHECK(u == best);
        self(self, tree.left[u], l, best - 1);
        self(self, tree.right[u], best + 1, r);
    };
    check(check, tree.root, 1, n);
}

void test() {
    for (int n : {1, 2, 99, 100, 999}) {
        vector<vector<int>> g(n + 1);
        for (int i = 2; i <= n; ++i) {
            g[i / 2].push_back(i);
            g[i].push_back(i / 2);
        }
        Hld h(g);
        vector<int> a(n + 1, LLONG_MIN);
        int mod = (n - 1) | 1;
        for (int u = 1; u <= n; ++u) a[u] = LLONG_MIN + mod * ((u + 1) % 7);
        for (int r = 0; r < 2; ++r) {
            auto y = subtree_modes(h, a);
            CHECK(!y[0]);
            for (int i = 1; i <= n; ++i) {
                map<int, int> f;
                int best = 0;
                i128 sum = 0;
                for (int k = h.in[i]; k <= h.out[i]; ++k) ++f[a[h.rev[k]]];
                for (auto [x, z] : f) {
                    if (z > best) best = z, sum = 0;
                    if (z == best) sum += x;
                }
                CHECK(sum == y[i]);
            }
            for (int& x : a) x = ~x;
        }
    }
    {
        int n = 100000;
        vector<int> a(n + 1, 0);
        CartesianTree t(a);
        CHECK(t.root == 1);
        for (int i = 1; i <= n; ++i)
            CHECK(!t.left[i] && t.right[i] == (i == n ? 0 : i + 1));
        iota(a.begin(), a.end(), 0LL);
        CartesianTree u(a);
        CHECK(u.root == n);
        for (int i = 1; i <= n; ++i) CHECK(!u.right[i] && u.left[i] == i - 1);
    }
    Hld empty(Tree{});
    CHECK(empty.root == 0 && empty.n == 0);
    CHECK(TreeHash(Tree{}).distinct_subtrees() == vector<int>{0});
    CHECK(!CartesianTree({0}).root);
    {
        // 两端 DFS 序差恰为 2^19，回归固定 19 列的越界。
        int n = (1LL << 19) + 1;
        Tree chain(n + 1);
        for (int i = 1; i < n; ++i) chain[i].push_back(i + 1);
        Hld h(chain);
        CHECK(h.kth_ancestor(n, n - 1) == 1);
        CHECK(h.kth_ancestor(n, n) == 0);
        LcaRmq rmq(h), other(chain);
        CHECK(other.lca(n, 1) == 1 && other.lca(n, n - 1) == n - 1);
        CHECK(rmq.lca(1, n) == 1 && rmq.lca(n, 2) == 2 && rmq.lca(n, n) == n);
    }
    {
        // 同一位不等于同一条链，两叶可同时有最低位。
        Tree g{{}, {5, 4, 3, 2}, {}, {}, {}, {}};
        LcaRmq rmq(g);
        CHECK(rmq.lca(3, 5) == 1);
        CHECK(LcaRmq(Tree{}).in.empty());
        CHECK(LcaRmq().in.empty());
    }
    stress("hld_lca", test_hld);
    stress("subtree_modes", test_modes);
    stress("tree_hash", test_hash);
    stress("cartesian_tree", test_cartesian);
}
