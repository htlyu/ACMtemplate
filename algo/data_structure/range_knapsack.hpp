#ifndef ACM_DATA_STRUCTURE_RANGE_KNAPSACK
#define ACM_DATA_STRUCTURE_RANGE_KNAPSACK
inline vector<int> range_knapsack(const vector<pair<int, int>>& items,
                                  const vector<array<int, 3>>& queries) {
    int n = ssize(items) - 1, cap = 0, high = 0;
    vector<int> ans(queries.size()), head(n + 1, -1), need(n + 1), at(n + 1);
    vector<i128> V(n + 1), W(n + 1);
    i128 free = 0;
    for (int i = 1; i <= n; i++) {
        auto [v, w] = items[i];
        if (w <= 0) v = w = 0;
        V[i] = V[i - 1] + v, W[i] = W[i - 1] + w;
        high = max(high, v ? w : 0), free += v ? 0 : w;
    }
    for (int j = 0; j < ssize(queries); j++) {
        auto [l, r, c] = queries[j];
        if (V[r] - V[l - 1] <= c)
            ans[j] = W[r] - W[l - 1];
        else if (l < r) {
            cap = max(cap, c);
            ans[j] = exchange(head[r & -bit_floor(u64((l - 1) ^ r))], j);
        }
    }
    // 最高不同位给出中心 m。ans 先串同组询问，预处理后 W 可改存单侧体积。
    auto solve = [&]<class T>(T) {
        vector<T> f, g;
        for (int m = 1; m <= n; m++) {
            if (head[m] < 0) continue;
            int lo = m, hi = m;
            for (int j = head[m]; j >= 0; j = ans[j]) {
                auto [l, r, c] = queries[j];
                lo = min(lo, l), hi = max(hi, r);
                for (int x : {l, m, r}) need[x] = max(need[x], c + 1);
            }
            i128 s[2]{}, v0 = V[m] - V[m - 1];
            for (int d : {-1, 1})
                for (int i = d > 0 ? hi : lo, h = 0; i != m; i -= d) {
                    W[i] = d > 0 ? V[i] - V[m] : V[m - 1] - V[i - 1];
                    s[d > 0] += at[i] = min<i128>(need[i], W[i] + 1);
                    need[i] = h = max(h, need[i]);
                }
            W[m] = at[m] = 0;
            int dir = s[0] < s[1] ? -1 : 1;
            g.resize(min(s[0], s[1]));
            // 保存侧的 at 从宽度改为行首，另一侧的 at 串起取反的询问编号。
            for (int j = head[m]; j >= 0;)
                j = exchange(ans[j], exchange(at[queries[j][dir < 0]], ~j));
            for (int d : {dir, -dir}) {
                int i = m + (d == dir ? d : 0);
                auto p = g.begin();
                f.assign(need[m], 0);
                for (; i != (d > 0 ? hi : lo) + d; i += d) {
                    auto [v, w] = items[i];
                    for (int k = exchange(need[i], 0) - 1; w > 0 && k >= v; k--)
                        f[k] = max<T>(f[k], f[k - v] + w);
                    if (d == dir)
                        p = copy_n(f.begin(), exchange(at[i], p - g.begin()), p);
                    else
                        for (int h = at[i]; h < 0;) {
                            auto [l, r, c] = queries[~h];
                            int x = dir > 0 ? r : l, best = f[c], z = at[x] + c;
                            int a = max<i128>(0, c - W[x]), b = min<i128>(c, W[i] + v0);
                            // 只有中心物品时，f 在 [a,b) 不变。
                            if (x != m && i == m) best = f[b] + g[z - b], b = a;
                            for (int k = a; x != m && k <= b; k++)
                                best = max<int>(best, f[k] + g[z - k]);
                            h = exchange(ans[~h], best);
                        }
                }
            }
        }
        return std::move(ans);
    };
    return free + cap * i128(high) <= UINT32_MAX ? solve(uint32_t{}) : solve(0LL);
}
#endif
