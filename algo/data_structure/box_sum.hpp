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

#ifndef ACM_DATA_STRUCTURE_BOX_SUM
#define ACM_DATA_STRUCTURE_BOX_SUM
inline vector<i128> box_sum(const vector<array<int, 4>>& p,
                            const vector<array<int, 6>>& q) {
    int n = p.size(), m = q.size();
    if (!n || !m) return vector<i128>(m);
    vector<int32_t> z(n + 2 * m), x(n + 2 * m);
    // t 为横向次序。k 为负表示点 ~k，否则是询问编号，贡献为前缀 r 减前缀 l。
    struct Event {
        int32_t t, k, l, r;
    };
    vector<Event> a;
    a.reserve(n + 4 * m);
    int h = 0, t = 0;
    bool prev = false;
    // 先压 z，再给每个 x 端点预留两个位置，最后照 y 序发出事件。
    scan_axes(p, q, {2, 0, 1}, [&](int d, int i, bool point) {
        int j = i + m;
        if (d == 2)
            z[j] = (h += point && !prev), prev = point;
        else if (!d)
            x[j] = t, t += 2 - point;
        else if (point)
            a.push_back({x[j], (int32_t)~i, z[j], 0});
        else {
            int32_t k = i < 0 ? j : i - n, u = k, w = n + m + k, l = z[u], r = z[w];
            if (i >= n) swap(l, r);
            a.push_back({x[u] + (i >= n), k, l, r});
            a.push_back({x[w] + (i >= n), k, r, l});
        }
    });
    vector<Event> b(a.size());
    vector<i128> bit(h + 1), ans(m);
    auto cdq = [&](auto&& self, int l, int r, auto& a, auto& b) -> void {
        if (r - l <= 20) {
            for (int i = l; i < r; ++i)
                if (a[i].k >= 0) {
                    auto [t, k, u, v] = a[i];
                    for (int j = l; j < i; ++j)
                        if (a[j].k < 0 && a[j].t < t) {
                            int x = a[j].l, w = p[~a[j].k][3];
                            ans[k] += (i128)w * ((x <= v) - (x <= u));
                        }
                }
            return;
        }
        int m = (l + r) / 2, u = l, v = m;
        for (int i = l; i < r; ++i) {
            auto [t, k, x, y] = a[i];
            if (t < m) {
                b[u++] = a[i];
                if (k < 0) {
                    int w = p[~k][3];
                    for (; x <= h; x += x & -x) bit[x] += w;
                }
            } else {
                b[v++] = a[i];
                if (k >= 0) {
                    for (; x; x -= x & -x) ans[k] -= bit[x];
                    for (; y; y -= y & -y) ans[k] += bit[y];
                }
            }
        }
        // 从所有更新点清空。非零祖先总能从某一条全非零路径到达。
        for (int i = l; i < m; ++i)
            if (b[i].k < 0)
                for (int x = b[i].l; x <= h && bit[x]; x += x & -x) bit[x] = 0;
        self(self, l, m, b, a);
        self(self, m, r, b, a);
    };
    cdq(cdq, 0, a.size(), a, b);
    return ans;
}
#endif
