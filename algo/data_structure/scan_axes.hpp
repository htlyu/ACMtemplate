#ifndef ACM_DATA_STRUCTURE_RADIX_SORT
#define ACM_DATA_STRUCTURE_RADIX_SORT
inline void radix_sort(vector<pair<int, int>>& a, vector<pair<int, int>>& b) {
    u64 diff = 0;
    for (auto [x, i] : a) diff |= x ^ a.front().first;
    b.resize(a.size());
    for (int h = 0; diff; h += 11, diff >>= 11) {
        if (!(diff & 2047)) continue;
        int c[2048]{};
        auto key = [&](int x) { return ((x ^ (1ULL << 63)) >> h) & 2047; };
        for (auto [x, i] : a) ++c[key(x)];
        partial_sum(c, c + 2048, c);
        for (auto p : views::reverse(a)) b[--c[key(p.first)]] = p;
        a.swap(b);
    }
}
#endif

#ifndef ACM_DATA_STRUCTURE_SCAN_AXES
#define ACM_DATA_STRUCTURE_SCAN_AXES
inline void scan_axes(const auto& p, const auto& q, initializer_list<int> dims,
                      auto visit) {
    int n = ssize(p), m = ssize(q);
    vector<pair<int, int>> a(n + 2 * m), b;
    // 负编号为下界，点排在上下界之间。稳定排序即闭区间。
    for (int d : dims) {
        for (int i = 0; i < n; i++) a[i + m] = {p[i][d], i};
        for (int i = 0; i < m; i++)
            a[i] = {q[i][d], i - m}, a[n + m + i] = {q[i][d + q[i].size() / 2], n + i};
        radix_sort(a, b);
        for (auto [x, i] : a) visit(d, i, i >= 0 && i < n);
    }
}
#endif
