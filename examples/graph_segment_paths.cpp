// CF786B。读 n q s，三种操作分别读 1 u v w、2 u l r w、3 v l r w。
// 从点 u 到点 v、从 u 到区间、从区间到 v 加非负有向边，输出源点 s 到各点的距离。
#include <bits/stdc++.h>
using namespace std;

#define int long long
using u64 = unsigned long long;

inline constexpr int graph_inf = LLONG_MAX;
struct WeightedArc {
    int to, weight, id = 0;
};
using WeightedGraph = vector<vector<WeightedArc>>;

inline void segment_nodes(int n, int l, int r, auto visit) {
    if (n && l == 1 && r == n) {
        visit(1);
        return;
    }
    for (l += n - 1, r += n; l < r; l /= 2, r /= 2) {
        if (l & 1) visit(l++);
        if (r & 1) visit(--r);
    }
}
struct SegmentGraph {
    int n;
    WeightedGraph g;
    // [n,2n) 两侧共用叶子。内部上行、下行编号各占 n−1 个。
    int up(int i) const { return i < n ? n + i : i - n + 1; }
    int down(int i) const { return i < n ? 2 * n - 1 + i : i - n + 1; }

    explicit SegmentGraph(int n) : n(n), g(max(1LL, 3 * n - 1)) {
        for (int i = 1; i < n; ++i) {
            g[down(i)] = {{down(2 * i), 0}, {down(2 * i + 1), 0}};
            for (int j : {2 * i, 2 * i + 1}) g[up(j)].emplace_back(up(i), 0);
        }
    }
    void from_range(int l, int r, int v, int w) {
        segment_nodes(n, l, r, [&](int i) { g[up(i)].emplace_back(v, w); });
    }
    void to_range(int u, int l, int r, int w) {
        segment_nodes(n, l, r, [&](int i) { g[u].emplace_back(down(i), w); });
    }
    void add(int l, int r, int a, int b, int w) {
        if (l > r || a > b) return;
        auto one = [&](int l, int r) {
            if (l == 1 && r == n) return 1LL;
            int x = l + n - 1, d = r - l + 1;
            return has_single_bit((u64)d) && !(x & (d - 1)) ? x / d : 0LL;
        };
        if (int i = one(l, r)) return to_range(up(i), a, b, w);
        if (int i = one(a, b)) return from_range(l, r, down(i), w);
        int v = g.size();
        // 从最高不同位劈开，左右两半的置位数恰为规范块数。
        int x = a + n - 1, y = b + n;
        u64 h = bit_floor((u64)(x ^ (y - 1)));
        int mid = (y - 1) & -h;
        g.emplace_back().reserve(popcount((u64)(mid - x)) + popcount((u64)(y - mid)));
        from_range(l, r, v, w);
        to_range(v, a, b, 0);
    }
};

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

// 主程序
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q, s;
    cin >> n >> q >> s;
    SegmentGraph graph(n);
    while (q--) {
        int type, x, l, r, w;
        cin >> type >> x >> l;
        if (type == 1)
            r = l;
        else
            cin >> r;
        cin >> w;
        if (type == 3)
            graph.from_range(l, r, x, w);
        else
            graph.to_range(x, l, r, w);
    }
    auto dist = distances(graph.g, s);
    for (int i = 1; i <= n; ++i)
        cout << (dist[i] == graph_inf ? -1 : dist[i]) << (i == n ? '\n' : ' ');
}
