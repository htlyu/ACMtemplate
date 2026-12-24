#ifndef ACM_DP_MONOTONE_DP
#define ACM_DP_MONOTONE_DP
// f[i] 取最小，平局选最右列。新列一旦不劣，之后始终不劣。
inline auto monotone_dp(int n, auto cost) {
    vector<decltype(cost(0LL, 1LL))> f(n + 1);
    vector<int> p(n + 1);
    int l[64]{}, t[64]{};
    auto val = [&](int j, int i) { return f[j] + cost(j, i); };
    // 只剩一列时直接比两端，遇到内部交点再用线性矩阵搜索。
    for (int i = 1, j = 0; i <= n; i++) {
        f[i] = val(j, i);
        if (i > 1) {
            if (auto y = val(i - 1, i); y <= f[i])
                j = i - 1, f[i] = y;
            else if (val(i - 1, n) <= val(j, n))
                break;
        }
        p[i] = j;
        if (i == n) return pair{move(f), move(p)};
    }
    vector<int> q(n);
    for (int h = 0, d = 1; d <= n; h++, d *= 2) t[h] = d, f[d] = val(p[d] = 0, d);
    for (int i = 1; i < n; i++) {
        int d = 1, h = 0;
        auto col = [&](int j) { return h ? q[j + d / 2] : j; };
        // 子层栈槽 k 是 d 的奇数倍。借 f[k] 存列 q[k] 在 k+d 行的值。
        while (!(i & d) && i + 2 * d <= n) {
            int& k = t[h];
            for (int x : {col(i - d), col(i)}) {
                while (k >= i + d && val(x, k + d) <= f[k]) k -= 2 * d;
                if (k + 3 * d <= n) k += 2 * d, q[k] = x, f[k] = val(x, k + d);
            }
            d *= 2;
            h++;
        }
        // 偶行补最后一列，奇行扫相邻偶行的最优列之间。
        for (; d; d /= 2, h--) {
            int &a = l[h], r = i + d;
            if (i & d) {
                auto y = h ? f[r - d / 2] : val(i, r);
                if (y <= f[r]) a = i, p[r] = col(i), f[r] = y;
            } else {
                int b = r + d <= n ? p[r + d] : col(i);
                f[r] = val(p[r] = col(a), r);
                while (col(a) < b) {
                    int x = col(a += d);
                    if (auto y = val(x, r); y <= f[r]) p[r] = x, f[r] = y;
                }
            }
        }
    }
    return pair{move(f), move(p)};
}
#endif
