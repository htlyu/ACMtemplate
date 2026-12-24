// 消耗战（洛谷 P2495）。读 n、带非负边权的树和询问数。
// 每次给 k 个关键点，输出切断它们与根 1 的最小总费用。
#include <bits/stdc++.h>
using namespace std;

#define int long long
using i128 = __int128_t;

inline string to_decimal(i128 x) {
    char s[40], *p = s + 40;
    constexpr int b = 1'000'000'000'000'000'000LL;
    // 每份余数加上 b 得 19 位。只留下后 18 位，最高的 1 由下一份覆盖。
    while (x != int64_t(x)) {
        to_chars(p - 19, p, b + abs(int64_t(x % b)));
        p -= 18, x /= b;
    }
    char a[20];
    return {copy_backward(a, to_chars(a, a + 20, int64_t(x)).ptr, p), s + 40};
}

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

inline i128 virtual_cut(const Hld& h, const vector<int>& cost, vector<int> keys) {
    if (keys.empty()) return 0;
    for (int& u : keys) u = h.in[u];
    ranges::sort(keys);
    int last = h.rev[keys.front()];
    if (last == h.root) return -1;
    vector<pair<int, int>> st;
    i128 ans = 0;
    for (int i = 1; i <= ssize(keys); ++i) {
        int u = i == ssize(keys) ? h.root : h.rev[keys[i]];
        if (h.is_ancestor(last, u)) continue;
        int v = h.lca(last, u);
        int sum = cost[last];
        // 从根到叶，切断费用上界单调不增，同上界可以一起结算。
        while (!st.empty() && (v == h.root || st.back().first <= cost[v])) {
            auto [cap, w] = st.back();
            st.pop_back();
            sum = min<i128>(cap, (i128)w + sum);
        }
        if (v == h.root)
            ans += sum;
        else
            st.emplace_back(cost[v], sum);
        last = u;
    }
    return ans;
}

// 主程序
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<vector<int>> g(n + 1);
    vector<array<int, 3>> edges(n - 1);
    for (auto& [u, v, w] : edges) {
        cin >> u >> v >> w;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    Hld h(g);
    vector<int> cost(n + 1, LLONG_MAX);
    for (auto [u, v, w] : edges) cost[h.parent[u] == v ? u : v] = w;
    for (int i = 2; i <= n; ++i) {
        int u = h.rev[i];
        cost[u] = min(cost[u], cost[h.parent[u]]);
    }
    int q;
    cin >> q;
    while (q--) {
        int k;
        cin >> k;
        vector<int> keys(k);
        for (int& u : keys) cin >> u;
        cout << to_decimal(virtual_cut(h, cost, keys)) << '\n';
    }
}
