#ifndef ACM_DATA_STRUCTURE_MO_FREQUENCY
#define ACM_DATA_STRUCTURE_MO_FREQUENCY
inline vector<int> mode_frequency(vector<int> a, const vector<pair<int, int>>& q) {
    if (q.empty()) return {};
    int n = ssize(a) - 1, m = q.size(), b = 4 * sqrt(m);

    vector<int> ans(m);
    auto solve = [&](auto zero) {
        using I = decltype(zero);
        vector<I> p(n), at(b + 17), cnt(n + 1), l(n + 1, -1), r(n + 1, -1);
        auto [x, y] = ranges::minmax(a | views::drop(1));
        if (u64(y) - x > u64(n)) {
            iota(p.begin(), p.end(), 1LL);
            ranges::sort(p, {}, [&](int i) { return a[i]; });
            int last = 0, c = 0;
            for (int i : p) {
                c += a[i] != last;
                last = exchange(a[i], c);
                ++cnt[c];
            }
        } else
            for (int i = 1; i <= n; ++i) ++cnt[a[i] -= x];
        for (int i = 0; i < m; ++i) ans[i] = exchange(l[q[i].first - 1], i);

        // 左端点递增入右桶，头插后同一右端内左端递减。l 改存各色游标。
        int h = 0;
        for (int i = 0; i <= n; ++i) {
            for (int j = l[i]; j >= 0;) j = exchange(ans[j], exchange(r[q[j].second], j));
            if (l[i] >= 0 && r[i] < 0) r[i] = -2;
            l[i] = h += cnt[i];
            cnt[i] = cnt[i] > b ? -h : h;
        }
        // at[k] 是轻色倒数第 k 次出现位置的最大值。r 的已读部分改存边界。
        h = 1;
        r[0] = 0;
        for (int i = 1; i <= n; ++i) {
            int c = a[i], t = --l[c], z = 1;
            p[t] = i;
            for (int j = 1; j + t < cnt[c]; ++j) at[j + 1] = max(at[j + 1], p[t + j]);
            for (int j = r[i]; j >= 0; j = exchange(ans[j], z)) {
                while (at[z + 16] >= q[j].first) z += 16;
                while (at[z + 1] >= q[j].first) ++z;
            }
            if (r[i] != -1) r[h++] = i;
        }
        // 重色的段尾取负。a[t] 暂存大于 t 的出现数加上段首。
        for (int c = 0; c <= n; ++c)
            if (cnt[c] < 0) {
                int i = l[c];
                for (int j = h; j;) {
                    int t = r[--j];
                    while (i < -cnt[c] && p[i] > t) ++i;
                    a[t] = i;
                }
                for (int j = 0; j < m; ++j) {
                    auto [x, y] = q[j];
                    ans[j] = max(ans[j], a[x - 1] - a[y]);
                }
            }
    };
    if (max(n, m) <= INT32_MAX)
        solve(int32_t{});
    else
        solve(0LL);
    return ans;
}
#endif
