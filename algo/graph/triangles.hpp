#ifndef ACM_GRAPH_TRIANGLES
#define ACM_GRAPH_TRIANGLES
inline int count_triangles(int n, const vector<array<int, 2>>& edges) {
    int active = 0;
    vector<int> d(n + 1);
    for (auto [u, v] : edges)
        if (u != v) {
            active += !d[u]++;
            active += !d[v]++;
        }
    if (ssize(edges) >= active * (i128)active / 16) {
        n = 0;
        for (int& x : d)
            if (x) x = ++n;

        int k = n / 64 + 1, ans = 0;
        vector<u64> a((n + 1) * k);
        for (auto [u, v] : edges)
            if (u != v) {
                u = d[u];
                v = d[v];
                if (u > v) swap(u, v);
                a[u * k + v / 64] |= 1ULL << (v & 63);
            }
        for (int i = 1; i <= n; ++i)
            for (int j = i / 64; j < k; ++j)
                for (u64 w = a[i * k + j]; w; w &= w - 1) {
                    int v = 64 * j + countr_zero(w);
                    for (int b = j; b < k; ++b)
                        ans += popcount(a[i * k + b] & a[v * k + b]);
                }
        return ans;
    }
    vector<int> p(n + 2);
    auto first = [&](int u, int v) { return pair{d[u], u} < pair{d[v], v} ? u : v; };
    for (auto [u, v] : edges)
        if (u != v) ++p[first(u, v)];
    partial_sum(p.begin(), p.end(), p.begin());
    vector<int> a(p.back());
    for (auto [u, v] : edges)
        if (u != v) {
            int z = first(u, v);
            a[--p[z]] = u ^ v ^ z;
        }
    // 唯有邻接表中出现过的点会被查，其度数已被去重时的负戳覆盖。
    int k = 0;
    for (int u = 1; u <= n; ++u)
        for (int j = exchange(p[u], k); j < p[u + 1]; ++j)
            if (d[a[j]] != -u) {
                d[a[j]] = -u;
                a[k++] = a[j];
            }
    p[n + 1] = k;
    int ans = 0;
    for (int u = 1; u <= n; ++u) {
        for (int i = p[u]; i < p[u + 1]; ++i) d[a[i]] = u;
        for (int i = p[u]; i < p[u + 1]; ++i)
            for (int j = p[a[i]]; j < p[a[i] + 1]; ++j) ans += d[a[j]] == u;
    }
    return ans;
}
#endif
