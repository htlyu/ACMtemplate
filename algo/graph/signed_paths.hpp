#ifndef ACM_GRAPH_CHECKED_DISTANCES
#define ACM_GRAPH_CHECKED_DISTANCES
constexpr i128 path_inf = i128(1) << 126;
vector<int> checked_distances(const vector<i128>& d) {
    vector<int> a(d.size(), LLONG_MAX);
    for (int i = 1; i < ssize(d); ++i)
        if (d[i] != path_inf) {
            if (d[i] < LLONG_MIN || d[i] >= LLONG_MAX) throw overflow_error("distance");
            a[i] = d[i];
        }
    return a;
}
#endif

#ifndef ACM_GRAPH_SIGNED_PATHS
#define ACM_GRAPH_SIGNED_PATHS
optional<vector<int>> bellman_ford(int n, const vector<array<int, 3>>& edges, int s) {
    int m = edges.size(), k = bit_width((u64)((m - 1) / 64));
    // 每块 2^k 条弧，out[u] 用一字记下所有含 u 的出边的块。
    vector<u64> out(n + 1);
    int limit = (LLONG_MAX - 1) / (n + 1);
    bool fit = true;
    for (int i = 0; i < m; i++) {
        auto [u, v, w] = edges[i];
        out[u] |= 1ULL << (i >> k);
        if (w < -limit || w > limit) fit = false;
    }
    auto run = [&](auto inf) -> optional<vector<int>> {
        vector<decltype(inf)> d(n + 1, s ? inf : 0);
        d[s] = 0;
        // 首次降低初值的点数，是无重复改善路径的边数上限。
        int touched = 0;
        vector<int> len(n + 1);
        u64 live = s ? out[s] : ~0ULL;
        // 方向按正 1、反 2、正 4 轮交替加倍。
        for (u64 pass = 1; live; ++pass) {
            int step = bit_width(pass) % 2 ? 1 : -1;
            for (int b = step > 0 ? 0 : 63; (u64)b < 64; b += step)
                if (live >> b & 1) {
                    live ^= 1ULL << b;
                    int l = b << k, r = min(m, (b + 1) << k);
                    for (int i = step > 0 ? l : r - 1; l <= i && i < r; i += step) {
                        auto [u, v, w] = edges[i];
                        if (d[u] != inf && d[u] + w < d[v]) {
                            touched += d[v] == (s ? inf : 0);
                            d[v] = d[u] + w;
                            if ((len[v] = len[u] + 1) > touched) return nullopt;
                            live |= out[v];
                        }
                    }
                }
        }
        if constexpr (sizeof(inf) == 8) {
            d[0] = LLONG_MAX;
            return d;
        } else
            return checked_distances(d);
    };
    return fit ? run(LLONG_MAX) : run(path_inf);
}
#endif
