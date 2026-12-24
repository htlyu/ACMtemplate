#ifndef ACM_DP_REROOT_DISTANCES
#define ACM_DP_REROOT_DISTANCES
inline vector<i128> reroot_distances(const vector<vector<int>>& g,
                                     const vector<int>& w = {}) {
    if (g.size() <= 1) return {0};
    vector<pair<int32_t, int32_t>> q;
    q.reserve(g.size());
    q.emplace_back(1, 0);
    for (int i = 0; i < ssize(q); i++) {
        auto [u, p] = q[i];
        for (int v : g[u])
            if (v != p) q.emplace_back(v, u);
    }
    vector<i128> a(g.size());
    u128 sum = 0;
    for (auto [u, p] : views::reverse(q)) {
        a[u] += w.empty() ? 1 : w[u];
        if (!p) break;
        a[p] += a[u];
        sum += a[u];
    }
    u128 total = exchange(a[1], sum);
    for (auto [u, p] : q | views::drop(1)) a[u] = a[p] + total - 2 * a[u];
    return a;
}
#endif
