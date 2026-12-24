#ifndef ACM_DATA_STRUCTURE_RANGE_MODE
#define ACM_DATA_STRUCTURE_RANGE_MODE
struct RangeMode {
    using P = pair<int32_t, int32_t>;
    int b;
    vector<int> value;
    vector<int32_t> a, p, id;
    vector<vector<P>> best;
    RangeMode(const vector<int>& v) : b(sqrt(v.size()) + 1), a(v.size()), id(v.size()) {
        int n = a.size();
        if (n - 1 > INT32_MAX) throw length_error("RangeMode");
        for (int i = 1; i < n; ++i) p.push_back(i);
        stable_sort(p.begin(), p.end(), [&](int i, int j) { return v[i] < v[j]; });
        for (int i = 0; i < ssize(p); ++i) {
            int j = p[i];
            if (value.empty() || value.back() != v[j]) value.push_back(v[j]);
            a[j] = value.size() - 1;
            id[j] = i;
        }
        best.resize(n / b + 1);
        for (int l = 1; l < n; l += b) {
            vector<int32_t> f(value.size());
            int cnt = 0, w = 0, i = l;
            for (int r = l; r < n; r += b) {
                for (; i < min(n, r + b); ++i) {
                    int z = ++f[a[i]];
                    if (z > cnt || (z == cnt && a[i] < a[w])) cnt = z, w = i;
                }
                best[l / b].emplace_back(cnt, w);
            }
        }
    }
    int query(int l, int r) const {
        if (a[l] == a[r] && id[r] - id[l] == r - l) return value[a[l]];
        int s = (l - 1) / b, t = (r - 1) / b;
        // 外层最小众数的首末两次都还在，截去两端后仍取它。
        auto [z, j] = best[s][t - s];
        if (j <= r && p[id[j] - z + 1] >= l) return value[a[j]];
        auto [cnt, w] = s + 1 < t ? best[s + 1][t - s - 2] : P{1, l};
        int ans = a[w];
        // 只在原值更小时允许同频替换。
        auto check = [&](int i, int d) {
            int x = a[i], k = id[i] + d * (cnt - (x < ans));
            while ((u64)k < p.size() && a[p[k]] == x && l <= p[k] && p[k] <= r) {
                cnt += x >= ans;
                ans = x;
                k += d;
            }
        };
        for (int i = l; i <= min(r, (s + 1) * b); ++i) check(i, 1);
        if (s < t)
            for (int i = r; i > t * b; --i) check(i, -1);
        return value[ans];
    }
};
#endif
