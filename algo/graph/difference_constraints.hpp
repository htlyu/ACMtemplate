#ifndef ACM_GRAPH_DIFFERENCE_CONSTRAINTS
#define ACM_GRAPH_DIFFERENCE_CONSTRAINTS
// x[v] >= x[u] + w，w 非负。反向 DFS，分量内部只许零边。
inline optional<vector<int>> least_assignment(int n, const vector<array<int, 3>>& edges,
                                              int base = 0) {
    int m = ssize(edges), t = -2 * n - 2, top = 0;
    vector<int> h(n + 1, -1), nxt(m), low(n + 1), p(n + 1), x(n + 1, base);
    for (int i = 0; i < m; ++i) nxt[i] = exchange(h[edges[i][1]], i);
    for (int s = 1; s <= n; ++s) {
        if (low[s]) continue;
        int u = s;
        while (u) {
            if (!low[u]) low[u] = t += 2;
            int& i = h[u];
            if (i < 0) {
                int v = u;
                u = p[v];
                if (low[v] & 1)
                    p[v] = exchange(top, v);
                else {
                    while (top && low[top] >= low[v]) {
                        x[top] = x[v];
                        low[top] = 1;
                        top = p[top];
                    }
                    low[v] = 1;
                }
                continue;
            }
            auto [v, b, w] = edges[i];
            if (!low[v]) {
                p[v] = u;
                u = v;
                continue;
            }
            i = nxt[i];
            if (w && (low[v] < 0 || x[v] > LLONG_MAX - w)) return nullopt;
            low[u] = min(low[u], low[v] | 1);
            x[u] = max(x[u], x[v] + w);
        }
    }
    x[0] = 0;
    return x;
}
#endif
