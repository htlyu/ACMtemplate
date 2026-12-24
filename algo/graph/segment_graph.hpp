#ifndef ACM_GRAPH_WEIGHTED_ARC
#define ACM_GRAPH_WEIGHTED_ARC
inline constexpr int graph_inf = LLONG_MAX;
struct WeightedArc {
    int to, weight, id = 0;
};
using WeightedGraph = vector<vector<WeightedArc>>;
#endif

#ifndef ACM_GRAPH_SEGMENT_GRAPH
#define ACM_GRAPH_SEGMENT_GRAPH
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
#endif
