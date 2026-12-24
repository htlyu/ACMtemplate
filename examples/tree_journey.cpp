// NOI 2018 归程。每组读连通图的长度和海拔，再按上次答案解码起点、水位。
// 车只能通过海拔严格高于水位的边，输出回到 1 的最短步行距离。
#include <bits/stdc++.h>
using namespace std;

#define int long long
using i128 = __int128_t;

inline constexpr int graph_inf = LLONG_MAX;
struct WeightedArc {
    int to, weight, id = 0;
};
using WeightedGraph = vector<vector<WeightedArc>>;

inline vector<int> distances(const WeightedGraph& g, int s) {
    vector<int> d(g.size(), graph_inf);
    if (g.size() <= 1) return d;
    d[s] = 0;
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> q;
    q.emplace(0, s);
    while (!q.empty()) {
        auto [x, u] = q.top();
        q.pop();
        if (x != d[u]) continue;
        for (auto [v, w, id] : g[u])
            if (w < d[v] - x) q.emplace(d[v] = x + w, v);
    }
    return d;
}

struct KruskalTree {
    struct Paths {
        int n, root;
        vector<int> parent, in, out, rev, top;
        explicit Paths(int m) : parent(m), in(m, 1), out(m), rev(m), top(m) { in[0] = 0; }
        // 建树时 rev 兼作并查集。0 未激活，负值的相反数是分量的重构根。
        int find(int u) { return rev[u] < 0 ? u : rev[u] = find(rev[u]); }
        void link(int p, int x) {
            if (x == p) return;
            parent[x] = p;
            in[p] += in[x];
            if (in[x] > in[top[p]]) swap(x, top[p]);
            // 换下来的轻儿子，先记它和之前轻儿子的总长。
            out[x] = in[p] - 1 - in[top[p]];
        }
        bool join(int u, int v, int p) {
            if ((u = find(u)) == (v = find(v))) return false;
            if (in[-rev[u]] < in[-rev[v]]) swap(u, v);
            link(p, -rev[u]);
            link(p, -rev[v]);
            rev[u] = -p;
            rev[v] = u;
            return true;
        }
        void finish(int r, const vector<int>& order = {}) {
            n = root = r;
            for (int i = 1; i < r; ++i)
                if (rev[i] < 0) link(r, -rev[i]);
            in[r] = 1;
            out[r] = top[r] = rev[1] = r;
            // 逆合并序，父区间已知。重儿子接左端，轻儿子从右向左排。
            for (int i = r - 1; i; --i) {
                int u = order.empty() ? i : order[i - 1], p = parent[u], s = in[u];
                top[u] = out[u] ? u : top[p];
                in[u] = out[u] ? out[p] - out[u] + 1 : in[p] + 1;
                out[u] = in[u] + s - 1;
                rev[in[u]] = u;
            }
            for (auto a : {&parent, &in, &out, &rev, &top}) a->resize(r + 1);
        }
        bool is_ancestor(int u, int v) const { return in[u] <= in[v] && in[v] <= out[u]; }
        int highest_ancestor(int u, auto ok) const {
            if (!ok(u)) return 0;
            while (parent[top[u]] && ok(parent[top[u]])) u = parent[top[u]];
            return *partition_point(rev.begin() + in[top[u]], rev.begin() + in[u],
                                    [&](int x) { return !ok(x); });
        }
        int lca(int u, int v) const {
            while (top[u] != top[v]) {
                if (in[u] < in[v]) swap(u, v);
                u = parent[top[u]];
            }
            return in[u] < in[v] ? u : v;
        }
    };
    int n;
    bool descending, vertex;
    vector<int> weight;
    Paths h;
    int key(int x) const { return descending ? ~x : x; }
    KruskalTree(int n, vector<array<int, 3>> edges, bool desc = false)
        : n(n), descending(desc), vertex(false),
          weight(n + min<int>(n, ssize(edges)) + 2), h(weight.size()) {
        int r = n + 1;
        ranges::sort(edges, {}, [&](auto e) { return key(e[2]); });
        for (int u = 1; u <= n; ++u) h.rev[u] = -u;
        for (auto [u, v, w] : edges)
            if (h.join(u, v, r)) weight[r++] = w;
        h.finish(r);
        weight.resize(r + 1);
    }
    KruskalTree(const vector<vector<int>>& g, const vector<int>& values,
                bool desc = false)
        : n(max<int>(0, ssize(values) - 1)), descending(desc), vertex(true),
          weight(n + 2), h(n + 2) {
        span order(weight.data(), n);
        iota(order.begin(), order.end(), 1LL);
        if (n && !is_sorted(values.begin() + 1, values.end()))
            ranges::sort(order, {}, [&](int u) { return values[u]; });
        if (desc) reverse(order.begin(), order.end());
        for (int u : order) {
            h.rev[u] = -u;
            for (int v : g[u])
                if (h.rev[v]) h.join(u, v, u);
        }
        h.finish(n + 1, weight);
        copy(values.begin(), values.end(), weight.begin());
    }
    int lca(int u, int v) const {
        int p = h.lca(u, v);
        return p == h.root ? 0 : p;
    }
    int component(int u, int limit, bool strict = false) const {
        return h.highest_ancestor(u, [&](int x) {
            return x != h.root && ((!vertex && x <= n) || key(weight[x]) < key(limit) ||
                                   (!strict && weight[x] == limit));
        });
    }
};

// 主程序
void solve() {
    int n, m;
    cin >> n >> m;
    WeightedGraph g(n + 1);
    vector<array<int, 3>> edges;
    for (int i = 1; i <= m; ++i) {
        int u, v, length, height;
        cin >> u >> v >> length >> height;
        g[u].push_back({v, length, i});
        g[v].push_back({u, length, i});
        edges.push_back({u, v, height});
    }
    auto best = distances(g, 1);
    KruskalTree t(n, move(edges), true);
    best.resize(t.h.n + 1, graph_inf);
    for (int i = t.h.n; i > 1; --i) {
        int u = t.h.rev[i], p = t.h.parent[u];
        best[p] = min(best[p], best[u]);
    }
    int q, k, s, last = 0;
    cin >> q >> k >> s;
    while (q--) {
        int v, p;
        cin >> v >> p;
        i128 delta = static_cast<i128>(k) * last;
        v = (v + delta - 1) % n + 1;
        p = (p + delta) % (static_cast<i128>(s) + 1);
        last = best[t.component(v, p, true)];
        cout << last << '\n';
    }
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) solve();
}
