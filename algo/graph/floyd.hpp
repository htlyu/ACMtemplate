#ifndef ACM_GRAPH_MIN_PLUS_ROW
#define ACM_GRAPH_MIN_PLUS_ROW
inline void min_plus_row(vector<int>& a, const vector<int>& b, int x) {
    if (x == LLONG_MAX) return;
    if (x >= 0) {
        int cap = LLONG_MAX - x;
        for (int j = 1; j < ssize(b); ++j) a[j] = min(a[j], x + min(cap, b[j]));
    } else {
        int low = LLONG_MIN - x;
        for (int j = 1; j < ssize(b); ++j)
            if (b[j] != LLONG_MAX) {
                if (b[j] < low) throw overflow_error("min-plus");
                a[j] = min(a[j], x + b[j]);
            }
    }
}
#endif

#ifndef ACM_GRAPH_FLOYD
#define ACM_GRAPH_FLOYD
// 有向图，可含负边，无负环。
inline vector<vector<int>> floyd(int n, const vector<array<int, 3>>& edges) {
    vector d(n + 1, vector<int>(n + 1, LLONG_MAX));
    for (int i = 1; i <= n; ++i) d[i][i] = 0;
    for (auto [u, v, w] : edges) d[u][v] = min(d[u][v], w);
    for (int k = 1; k <= n; ++k)
        for (auto& row : d) min_plus_row(row, d[k], row[k]);
    return d;
}
#endif
