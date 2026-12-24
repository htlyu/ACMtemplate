#ifndef ACM_GRAPH_RESIDUE_PATHS
#define ACM_GRAPH_RESIDUE_PATHS
struct ResiduePaths {
    int q = 0, g = 0;
    vector<u64> level;
    explicit ResiduePaths(const vector<int>& a) {
        for (int x : a)
            if (x) {
                if (!q || x < q) q = x;
                g = gcd(g, x);
            }
        if (!q) return;
        int m = q / g, d = m;
        level.assign(m, LLONG_MAX);
        level[0] = 0;
        for (int x : a) {
            int r = x % q / g;
            u64 w = x / q;
            if (level[r] <= w) continue;
            int k = gcd(m, r);
            // 只处理与上一轮可达余数相交的环。
            d = gcd(d, r);
            for (int i = 0; i < k; i += d) {
                int u = i, left = m / k;
                for (;;) {
                    u64 t = level[u] + w;
                    if ((u += r) >= m) u -= m, ++t;
                    // 闭环后继续到首次不改善。
                    if (--left <= 0 && level[u] <= t) break;
                    level[u] = min(level[u], t);
                }
            }
        }
    }
    i128 minimum(int i) const {
        return i % g ? i128(1) << 126 : i128(level[i / g]) * q + i;
    }
    i128 count(int l, int r) const {
        l = max(0LL, l);
        if (l > r) return 0;
        if (!q) return l == 0;
        u64 a = l / q, b = r / q, ans = 0;
        int p = (u64(l % q) + g - 1) / g, s = r % q / g;
        for (int i = 0; i < ssize(level); ++i) {
            u64 lo = max(level[i], a + (i < p)), hi = b + (i <= s);
            if (lo < hi) ans += hi - lo;
        }
        return ans;
    }
};
#endif
