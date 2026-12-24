#ifndef ACM_DATA_STRUCTURE_DOMINANCE_CHAIN
#define ACM_DATA_STRUCTURE_DOMINANCE_CHAIN
inline optional<i128> dominance_chain(vector<array<int, 5>> p) {
    if (p.empty()) return nullopt;
    int hi = LLONG_MIN;
    i128 total = 0;
    erase_if(p, [&](const auto& a) {
        hi = max(hi, a[4]);
        total += max(0LL, a[4]);
        return a[4] <= 0;
    });
    if (p.empty()) return hi;
    ranges::sort(p);
    int n = p.size();
    auto desc = [](auto& a, auto& b) {
        return a[1] > b[1] || a[2] > b[2] || a[3] > b[3];
    };
    if (ranges::adjacent_find(p, desc) == p.end()) return total;
    for (int d : {1, 2, 3})
        if (ranges::adjacent_find(p, [&](auto& a, auto& b) { return a[d] <= b[d]; }) ==
            p.end())
            return hi;
    vector<int32_t> id(n);
    iota(id.begin(), id.end(), 0LL);
    // 同值按外层次序打破平局，z 和 t 只需比较严格秩。最后留下 y 序。
    for (int d : {3, 2, 1}) {
        ranges::sort(id, {}, [&](int i) { return pair{p[i][d], i}; });
        if (d != 1)
            for (int j = 0; j < n; j++) p[id[j]][d] = j + 1;
    }
    id.resize(3 * n);
    auto run = [&]<class T>(T) {
        vector<T> dp(n), bit(n + 1);
        auto solve = [&](auto&& self, int l, int r, int32_t* a) -> void {
            int k = r - l, m = (l + r) / 2;
            if (k == 1) return void(dp[l] += p[l][4]);
            // 父序、右序、左序依次排开。左递归完成后，它的空间可供 cross 使用。
            auto right = a + k, left = right + (r - m);
            partition_copy(a, a + k, left, right, [&](int x) { return x < m; });
            // 只有所有右点均排在所有左点前面时，才不可能按 y 转移。
            bool can = left[0] != a[r - m];
            self(self, l, m, left);
            auto cross = [&](auto&& rec, int32_t* a, int32_t* b, int k, int l,
                             int r) -> void {
                if (k <= 44) {
                    for (int i = 0; i < k; i++)
                        if (a[i] >= m) {
                            int x = a[i];
                            for (int j = 0; j < i; j++) {
                                int y = a[j];
                                if (y < m && dp[y] > dp[x] && p[y][2] < p[x][2] &&
                                    p[y][3] < p[x][3])
                                    dp[x] = dp[y];
                            }
                        }
                    return;
                }
                int mid = (l + r) / 2, u = 0, v = 0;
                for (int i = 0; i < k; i++) {
                    int x = a[i], t = p[x][3];
                    if (p[x][2] <= mid) {
                        a[u++] = x;
                        if (x < m)
                            for (; t <= n && bit[t] < dp[x]; t += t & -t) bit[t] = dp[x];
                    } else {
                        b[v++] = x;
                        if (x >= m)
                            for (; t; t -= t & -t) dp[x] = max(dp[x], bit[t]);
                    }
                }
                for (int i = 0; i < u; i++)
                    if (a[i] < m)
                        for (int t = p[a[i]][3]; t <= n && bit[t]; t += t & -t)
                            bit[t] = 0;
                // 两个前缀分存左右子序，每个子序恰能借用另一个数组的空后缀。
                rec(rec, a, b + v, u, l, mid);
                rec(rec, b, a + u, v, mid + 1, r);
            };
            if (can) cross(cross, a, left, k, 1, n);
            self(self, m, r, right);
        };
        solve(solve, 0, n, id.data());
        return ranges::max(dp);
    };
    return total <= LLONG_MAX ? run(0LL) : run(i128{});
}
#endif
