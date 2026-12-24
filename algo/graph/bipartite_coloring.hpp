#ifndef ACM_GRAPH_BIPARTITE_COLORING
#define ACM_GRAPH_BIPARTITE_COLORING
inline optional<vector<int>> bipartite_coloring(int n,
                                                const vector<array<int, 2>>& edges) {
    vector<int> p(n + 1, n + 1);
    int i = 0;
    // 正负父点表示同色或异色，根存 n 加集合大小。已填好的前缀也可作根。
    auto find = [&](auto&& self, int x) -> int {
        int u = abs(x);
        if (u < i || p[u] > n) return x;
        p[u] = self(self, p[u]);
        return x < 0 ? -p[u] : p[u];
    };
    for (auto [u, v] : edges) {
        int a = find(find, u), b = find(find, v);
        if (a == b) return nullopt;
        if (a == -b) continue;
        u = abs(a), v = abs(b);
        if (p[u] > p[v]) swap(u, v);
        p[v] += p[u] - n;
        p[u] = (a < 0) == (b < 0) ? -v : v;
    }
    p[0] = 0;
    for (i = 1; i <= n; ++i) {
        int x = find(find, i);
        if (abs(x) >= i) {
            p[abs(x)] = x < 0 ? -i : i;
            p[i] = 1;
        } else
            p[i] = x < 0 ? 3 - p[-x] : p[x];
    }
    return p;
}
#endif
