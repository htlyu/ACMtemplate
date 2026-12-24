#ifndef ACM_TREE_PRIM
#define ACM_TREE_PRIM
inline optional<i128> prim(const vector<vector<int>>& g) {
    int n = ssize(g) - 1, u = 1;
    vector<pair<int, int>> a(n + 1);
    for (int i = 2; i <= n; ++i) a[i] = {i, LLONG_MAX};
    i128 sum = 0;
    for (int k = n; k > 1; --k) {
        int p = 0, w = LLONG_MAX;
        for (int i = 2; i <= k; ++i) {
            auto& [v, d] = a[i];
            d = min(d, g[u][v]);
            if (d < w) p = i, w = d;
        }
        if (!p) return nullopt;
        sum += w;
        u = a[p].first;
        a[p] = a[k];
    }
    return sum;
}
#endif
