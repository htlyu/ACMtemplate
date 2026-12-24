// 树上数颜色。读 n、q、点颜色、n-1 条无向边和 q 对端点，输出路径上不同颜色数。
#include <bits/stdc++.h>
using namespace std;

#define int long long
using u64 = unsigned long long;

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

inline auto mo_order(int n, int m, auto key, bool roll = false) {
    if (!m) n = 0;
    int b = n / sqrt(m + 1) + 1, h = roll ? 0 : bit_width((u64)n / (m + 1));
    vector<int> end((u64(n) >> h) + 1, -1), head(n / b + 1, -1), next(m);
    for (int i = 0; i < m; ++i) {
        auto [x, y] = key(i);
        int j = !roll && x / b % 2 ? n - y : y;
        next[i] = exchange(end[j >> h], i);
    }
    // 从右端大桶向小桶扫，头插到左块，next 原位换链。
    for (int i : views::reverse(end))
        while (i >= 0) i = exchange(next[i], exchange(head[key(i).first / b], i));
    return tuple{b, move(head), move(next)};
}

inline vector<int> tree_mo(const Hld& h, vector<pair<int, int>> q, auto toggle,
                           auto get) {
    if (q.empty()) return {};
    auto entry = [&](int u) { return 2 * h.in[u] - h.depth[u]; };
    auto [b, head, ans] = mo_order(entry(h.rev[h.n]), ssize(q), [&](int i) {
        auto& [u, v] = q[i];
        if (h.in[u] > h.in[v]) swap(u, v);
        return pair{entry(u), entry(v)};
    });
    // 固定 w 跨过 u 与父亲的边，路径只需切换其中一个端点。
    auto walk = [&](int u, int v, int w) {
        while (u != v) {
            if (h.in[u] < h.in[v]) swap(u, v);
            int p = h.parent[u];
            toggle(h.is_ancestor(u, w) ? p : u);
            u = p;
        }
    };
    int x = h.root, y = x;
    toggle(x);
    for (int i : head)
        while (i >= 0) {
            auto [u, v] = q[i];
            walk(x, u, y);
            walk(y, v, u);
            x = u, y = v;
            i = exchange(ans[i], get());
        }
    return ans;
}

struct Ranks {
    vector<int> value, id;
    Ranks(const vector<int>& a) : value(a), id(a.size()) {
        auto p = value | views::drop(1);
        iota(p.begin(), p.end(), 1LL);
        ranges::sort(p, {}, [&](int i) { return a[i]; });
        int m = 0;
        for (int i : p) {
            if (!m || value[m] != a[i]) value[++m] = a[i];
            id[i] = m;
        }
        value.resize(m + !a.empty());
    }
    int size() const { return ssize(value) - !value.empty(); }
};

inline vector<int> path_distinct(const Hld& h, const vector<int>& color,
                                 const vector<pair<int, int>>& q) {
    auto [cnt, id] = Ranks(color);
    ranges::fill(cnt, 0);
    int total = 0;
    auto toggle = [&](int u) {
        int& x = id[u];
        if (x > 0)
            total += !cnt[x]++;
        else
            total -= !--cnt[-x];
        x = -x;
    };
    return tree_mo(h, q, toggle, [&] { return total; });
}

// 主程序
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;
    vector<int> color(n + 1);
    for (int i = 1; i <= n; ++i) cin >> color[i];
    vector<vector<int>> g(n + 1);
    for (int i = 1; i < n; ++i) {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    vector<pair<int, int>> queries(q);
    for (auto& [x, y] : queries) cin >> x >> y;
    for (int value : path_distinct(Hld(g), color, queries)) cout << value << '\n';
}
