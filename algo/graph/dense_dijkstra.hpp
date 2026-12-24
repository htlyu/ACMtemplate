#ifndef ACM_GRAPH_DENSE_DIJKSTRA
#define ACM_GRAPH_DENSE_DIJKSTRA
inline vector<int> dense_dijkstra(const vector<vector<int>>& g, int s) {
    int n = ssize(g) - 1;
    vector<int> d(n + 1, LLONG_MAX);
    if (n <= 0) return d;
    d[s] = 0;
    while (s) {
        auto& row = g[s];
        u64 x = d[s], best = LLONG_MAX;
        d[s] |= LLONG_MIN;
        s = 0;
        for (int v = 1; v <= n; ++v)
            if (d[v] >= 0) {
                d[v] = min<u64>(d[v], x + row[v]);
                if ((u64)d[v] < best) best = d[s = v];
            }
    }
    for (auto& x : d) x &= LLONG_MAX;
    return d;
}
#endif
