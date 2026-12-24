#ifndef ACM_GRAPH_MIN_CYCLE
#define ACM_GRAPH_MIN_CYCLE
// 非负无向图。返回至少三点的最小环和全源距离，忽略自环与二边环。
inline pair<int, vector<vector<int>>> min_cycle(int n,
                                                const vector<array<int, 3>>& edges) {
    vector d(n + 1, vector<int>(n + 1, LLONG_MAX));
    for (auto [u, v, w] : edges) {
        if (u > v) swap(u, v);
        d[u][v] = min(d[u][v], w);
    }
    int ans = LLONG_MAX;
    vector<int> tag(n + 1);
    for (int k = 1; k <= n; ++k) {
        auto& x = d[k];
        x[k] = 0;
        // 上三角保留原边。先用已经过其他邻居的路径闭环，再加入本边。
        for (int i = 1; i < k; ++i) {
            u64 w = d[i][k];
            ans = min<u64>(ans, w + x[i]);
            if (w >= (u64)x[i]) continue;
            for (int j = 1; j < k; ++j) {
                u64 h = d[i][j];
                if (w + x[j] < h) tag[j] = k;
                x[j] = min<u64>(x[j], w + h);
            }
        }
        // 一条经 k 变短的路，先加入的那一侧必在另一侧加入时被标记。
        for (int i = 1; i < k; ++i) {
            d[i][k] = x[i];
            if (tag[i] != k) continue;
            for (int j = 1; j < k; ++j) {
                u64 t = (u64)x[i] + x[j];
                if (t < (u64)d[i][j]) d[i][j] = d[j][i] = t;
            }
        }
    }
    return {ans, move(d)};
}
#endif
