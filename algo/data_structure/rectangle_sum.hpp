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

#ifndef ACM_DATA_STRUCTURE_RECTANGLE_SUM
#define ACM_DATA_STRUCTURE_RECTANGLE_SUM
inline vector<i128> rectangle_sum(const vector<array<int, 3>>& p,
                                  const vector<array<int, 4>>& q) {
    int n = p.size(), m = q.size();
    if (!n || !m) return vector<i128>(m);
    vector<int32_t> rank(n + 2 * m);
    vector<i128> bit(n + 1), ans(m);
    // 两个查询端点之间的一段点共用一个横坐标槽。
    int h = 0;
    bool prev = false;
    scan_axes(p, q, {0, 1}, [&](int d, int k, bool point) {
        if (!d)
            rank[k + m] = (h += point && !prev), prev = point;
        else if (point) {
            for (int i = rank[k + m]; i <= h; i += i & -i) bit[i] += p[k][2];
        } else {
            int j = k < 0 ? k + m : k - n, l = rank[j], r = rank[n + m + j];
            if (k < 0) swap(l, r);
            for (; r; r -= r & -r) ans[j] += bit[r];
            for (; l; l -= l & -l) ans[j] -= bit[l];
        }
    });
    return ans;
}
#endif
