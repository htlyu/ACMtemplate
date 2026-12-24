// 洛谷 P3384。读 n,m,root,mod、点权、树边。操作 1/2 为路径加/求和，
// 3/4 为子树加/求和，输出查询值对 mod 的最小非负余数。
#include <bits/stdc++.h>
using namespace std;

#define int long long
using u64 = unsigned long long;
using i128 = __int128_t;
using u128 = __uint128_t;

struct RangeAddTree {
    struct Node {
        u128 loss;
        u64 g[2];
    };
    int n;
    i128 mx = 0;
    // 每个切分点 m 只出现一次，恰好对应一个内点。
    vector<Node> tr;
    explicit RangeAddTree(const vector<int>& a) : n(max<int>(0, ssize(a) - 1)), tr(n) {
        i128 sum = 0;
        auto build = [&](auto&& f, int l, int r) -> int {
            if (l == r) return sum += a[l], a[l];
            auto before = sum;
            int m = (l + r) >> 1, x = f(f, l, m), y = f(f, m + 1, r), z = max(x, y);
            tr[m] = {u128(z) * (r - l + 1) - (sum - before), u64(z) - x, u64(z) - y};
            return z;
        };
        if (n) mx = build(build, 1, n);
    }
    // loss=区间长乘区间最大值减去区间和。整段加无需改写节点。
    template <bool point = false> void add(int a, int b, int d) {
        if (a > b) return;
        u128 v = d;
        auto go = [&](auto&& f, int l, int r, i128 z) -> i128 {
            if (a <= l && r <= b) {
                // 点赋值在叶子取到旧值后转成差，回溯时仍是加法。
                if (point) v -= z;
                return z + v;
            }
            int m = (l + r) >> 1;
            auto& u = tr[m];
            i128 x = z - u.g[0], y = z - u.g[1];
            if (a <= m) x = f(f, l, m, x);
            if (m < b) y = f(f, m + 1, r, y);
            i128 h = max(x, y);
            u.loss +=
                (u128(h) - z) * (r - l + 1) - v * (point ? 1 : min(r, b) - max(l, a) + 1);
            u.g[0] = h - x;
            u.g[1] = h - y;
            return h;
        };
        mx = go(go, 1, n, mx);
    }
    void set(int i, int v) { add<true>(i, i, v); }
    int walk(int a, int b, auto accept) const {
        if (a > b) return a - 1;
        auto go = [&](auto&& f, int l, int r, i128 z) -> bool {
            while (l < r) {
                int m = (l + r) >> 1;
                auto& u = tr[m];
                if (a <= l && r <= b && accept(u128(z) * (r - l + 1) - u.loss, z))
                    return true;
                if (b <= m)
                    r = m, z -= u.g[0];
                else {
                    if (a <= m && !f(f, l, m, z - u.g[0])) return false;
                    l = m + 1;
                    z -= u.g[1];
                }
            }
            return accept(z, z) || (b = l - 1, false);
        };
        go(go, 1, n, mx);
        return b;
    }
    i128 sum(int l, int r) const {
        u128 s = 0;
        walk(l, r, [&](i128 x, i128) { return s += x, true; });
        return s;
    }
    int maximum(int l, int r) const {
        i128 z = LLONG_MIN;
        walk(l, r, [&](i128, i128 x) { return z = max(z, x), true; });
        return z;
    }
    int max_right(int l, int r, i128 limit) const {
        if (limit < 0) return l - 1;
        return walk(l, r, [&](i128 x, i128) { return x <= limit && (limit -= x, true); });
    }
};

struct Hld {
    int n, root;
    vector<int> parent, depth, top, in, out, rev, heavy, size;
    explicit Hld(const vector<vector<int>>& g = {}, int start = 1)
        : n(g.empty() ? 0 : g.size() - 1), root(n ? start : 0), parent(n + 1),
          depth(n + 1), top(n + 1), in(n + 1), out(n + 1), rev(n + 1), heavy(n + 1),
          size(n + 1, 1) {
        size[0] = 0;
        if (!n) return;
        assert(1 <= root && root <= n);
        int m = 1;
        rev[1] = root;
        for (int i = 1; i <= m; ++i) {
            int u = rev[i];
            for (int v : g[u])
                if (v != parent[u]) {
                    assert(v != root && !parent[v]);
                    parent[v] = u;
                    depth[v] = depth[u] + 1;
                    rev[++m] = v;
                }
        }
        assert(m == n);
        for (int i = n; i > 1; --i) {
            int u = rev[i], p = parent[u];
            size[p] += size[u];
            if (size[u] > size[heavy[p]]) heavy[p] = u;
        }
        // 轻子树从父区间右端拿整段，最左边留给重子树。
        out[0] = n;
        for (int i = 1; i <= n; ++i) {
            int u = rev[i], p = parent[u];
            bool light = heavy[p] != u;
            if (light) out[p] -= size[u];
            top[u] = light ? u : top[p];
            in[u] = (light ? out[p] : in[p]) + 1;
            out[u] = in[u] + size[u] - 1;
        }
        for (int u = 1; u <= n; ++u) {
            rev[in[u]] = u;
            out[u] = in[u] + size[u] - 1;
        }
    }

    bool is_ancestor(int u, int v) const { return in[u] <= in[v] && in[v] <= out[u]; }
    int kth_ancestor(int u, int k) const {
        if (k < 0 || k > depth[u]) return 0;
        int d = depth[u] - k;
        while (depth[top[u]] > d) u = parent[top[u]];
        return rev[in[u] - depth[u] + d];
    }
    int highest_ancestor(int u, auto ok) const {
        if (!ok(u)) return 0;
        while (parent[top[u]] && ok(parent[top[u]])) u = parent[top[u]];
        return *partition_point(rev.begin() + in[top[u]], rev.begin() + in[u],
                                [&](int x) { return !ok(x); });
    }
    int path(int u, int v, auto f, bool edges = false) const {
        while (true) {
            if (in[u] > in[v]) swap(u, v);
            if (top[u] == top[v]) break;
            f(in[top[v]], in[v]);
            v = parent[top[v]];
        }
        if (in[u] + edges <= in[v]) f(in[u] + edges, in[v]);
        return u;
    }
    int lca(int u, int v) const {
        return path(u, v, [](int, int) {});
    }
};

// 主程序
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, root, mod;
    cin >> n >> m >> root >> mod;
    vector<int> w(n + 1), a(n + 1);
    for (int i = 1; i <= n; ++i) cin >> w[i];
    vector<vector<int>> g(n + 1);
    for (int i = 1; i < n; ++i) {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    Hld h(g, root);
    for (int u = 1; u <= n; ++u) a[h.in[u]] = w[u] % mod;
    RangeAddTree tree(a);
    while (m--) {
        int op, x, y = 0, z = 0;
        cin >> op >> x;
        if (op <= 2) cin >> y;
        if (op & 1) cin >> z;
        i128 sum = 0;
        auto apply = [&](int l, int r) {
            if (op & 1)
                tree.add(l, r, z % mod);
            else
                sum += tree.sum(l, r);
        };
        if (op <= 2)
            h.path(x, y, apply);
        else
            apply(h.in[x], h.out[x]);
        if (!(op & 1)) cout << static_cast<int>((sum % mod + mod) % mod) << '\n';
    }
}
