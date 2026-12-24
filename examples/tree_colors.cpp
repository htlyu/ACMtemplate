// 树上染色。读 n、树边和询问数，每次给 k,m、k 对起点和速度、m 个目标点。
// 每轮按编号依次扩张，输出各目标点最终的颜色编号。
#include <bits/stdc++.h>
using namespace std;

#define int long long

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

struct VirtualTree {
    vector<int> node{0}, parent{0}, id;
    VirtualTree(const Hld& h, const vector<int>& keys) : id(keys.size()) {
        if (!h.n) return;
        vector<pair<int, int>> a(keys.size() + 1);
        a.back() = {1, -1};
        for (int i = 0; i < ssize(keys); ++i) a[i] = {h.in[keys[i]], i};
        ranges::sort(a, greater{}, &pair<int, int>::first);
        node.reserve(2 * a.size());
        parent.reserve(2 * a.size());
        // 先借 parent 作栈。下一个不同的键必在当前子树之外。
        parent.push_back(h.root);
        for (auto [x, i] : a) {
            int u = h.rev[x], v = h.lca(parent.back(), u);
            while (h.in[parent.back()] > h.in[v]) {
                node.push_back(parent.back());
                parent.pop_back();
            }
            if (parent.back() != v) parent.push_back(v);
            if (u != v) parent.push_back(u);
            if (i >= 0) id[i] = node.size();
        }
        node.push_back(h.root);
        reverse(node.begin() + 1, node.end());
        parent[1] = 0;
        for (int i = 2; i < ssize(node); ++i) {
            int p = i - 1;
            while (!h.is_ancestor(node[p], node[i])) p = parent[p];
            parent.push_back(p);
        }
        for (int& i : id) i = node.size() - i;
    }
    int index(const Hld& h, int u) const {
        auto p = lower_bound(node.begin() + 1, node.end(), h.in[u],
                             [&](int v, int x) { return h.in[v] < x; });
        return p != node.end() && *p == u ? p - node.begin() : 0;
    }
};

inline vector<int> virtual_colors(const Hld& h, const vector<array<int, 2>>& starts,
                                  const vector<int>& targets) {
    vector<int> keys;
    keys.reserve(targets.size() + starts.size());
    keys.insert(keys.end(), targets.begin(), targets.end());
    for (auto [u, w] : starts) keys.push_back(u);
    VirtualTree t(h, keys);
    int n = t.node.size();
    using State = array<int, 3>;
    vector<State> a(n, {LLONG_MAX, 0, 0});
    for (int i = 0; i < ssize(starts); ++i) a[t.id[targets.size() + i]] = {0, i + 1, 0};
    for (int& u : t.node) u = h.depth[u];
    auto send = [&](int u, int v) {
        auto [r, c, d] = a[u];
        if (!c || a[v][1] == c || !a[v][0]) return;
        d += abs(t.node[u] - t.node[v]);
        a[v] = min(a[v], State{(d - 1) / starts[c - 1][1] + 1, c, d});
    };
    // 外面来的颜色必须先经过本点。先比较子树内，再补父亲的胜者。
    for (int i = n - 1; i > 1; --i) send(i, t.parent[i]);
    for (int i = 2; i < n; ++i) send(t.parent[i], i);
    t.id.resize(targets.size());
    for (int& i : t.id) i = a[i][1];
    return move(t.id);
}

// 主程序
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<vector<int>> g(n + 1);
    for (int i = 1; i < n; ++i) {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    Hld h(g);
    int q;
    cin >> q;
    while (q--) {
        int k, m;
        cin >> k >> m;
        vector<array<int, 2>> starts(k);
        vector<int> targets(m);
        for (auto& [u, speed] : starts) cin >> u >> speed;
        for (int& u : targets) cin >> u;
        auto ans = virtual_colors(h, starts, targets);
        for (int i = 0; i < m; ++i) cout << (i ? " " : "") << ans[i];
        cout << '\n';
    }
}
