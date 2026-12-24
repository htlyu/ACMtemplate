#ifndef ACM_TREE_BORUVKA
#define ACM_TREE_BORUVKA
inline optional<i128> boruvka(int n, const vector<array<int, 3>>& edges) {
    if (ssize(edges) < n - 1) return nullopt;
    vector<int> p(n + 1, LLONG_MAX), w = p;
    i128 sum = 0;
    for (int k = n; k > 1;) {
        // 首轮用 p 作邻块。每轮清掉的 k 个权值槽，正好容纳下轮两表。
        int* to = k == n ? p.data() : w.data() + k;
        for (auto [u, v, x] : edges) {
            if (k < n) u = -p[u], v = -p[v];
            if (u == v) continue;
            if (x <= w[u]) to[u] = v, w[u] = x;
            if (x <= w[v]) to[v] = u, w[v] = x;
        }
        int m = 0;
        for (int i = 1; i <= k; i++) {
            int v = to[i], x = exchange(w[i], LLONG_MAX);
            if (v == LLONG_MAX) return nullopt;
            if (to[v] == i)
                to[i] = --m;
            else
                sum += x;
        }
        if (m == -1) break;
        for (int i = 1; i <= k; i++) {
            int u = i, v = i;
            while (to[u] > 0) u = to[u];
            while (to[v] > 0) v = exchange(to[v], to[u]);
        }
        if (k < n)
            for (int i = 1; i <= n; i++) p[i] = to[-p[i]];
        k = -m;
    }
    return sum;
}
#endif
