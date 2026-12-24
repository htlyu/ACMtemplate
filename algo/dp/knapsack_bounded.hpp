#ifndef ACM_DP_KNAPSACK_RELAX
#define ACM_DP_KNAPSACK_RELAX
inline void knapsack_relax(int& best, int prev, auto value) {
    int x;
    if (prev == LLONG_MIN) return;
    if (!__builtin_add_overflow(prev, value, &x))
        best = max(best, x);
    else if (value > 0)
        throw overflow_error("knapsack value");
}
#endif

#ifndef ACM_DP_KNAPSACK
#define ACM_DP_KNAPSACK
inline void knapsack_01(vector<int>& dp, int v, i128 w) {
    assert(v >= 0);
    for (int j = ssize(dp) - 1; j >= v; --j) knapsack_relax(dp[j], dp[j - v], w);
}
inline void knapsack_unbounded(vector<int>& dp, int v, int w) {
    assert(v > 0);
    for (int j = v; j < ssize(dp); ++j) knapsack_relax(dp[j], dp[j - v], w);
}
#endif

#ifndef ACM_DP_KNAPSACK_BOUNDED
#define ACM_DP_KNAPSACK_BOUNDED
inline void knapsack_bounded(vector<int>& dp, int v, int w, int count) {
    assert(v > 0 && count >= 0 && !dp.empty());
    if (!count) return;
    int n = ssize(dp);
    if (count >= (n - 1) / v) return knapsack_unbounded(dp, v, w);
    if (count == 1) return knapsack_01(dp, v, w);
    int len = count * v;
    i128 gain = i128(count) * w;
    for (int r = n; r > 0; r -= len + v) {
        int l = max(0LL, r - len - v);
        // 块内最多取 count 件。倒序处理块，前一块仍为旧值。
        for (int j = l + v; j < r; ++j) knapsack_relax(dp[j], dp[j - v], w);
        if (!l) break;
        for (int i = r - v - 1; i >= r - 2 * v; --i) {
            i128 best = i128(LLONG_MIN) + min<i128>(gain, 0);
            for (int j = i; j >= l; j -= v) {
                if (j >= len && dp[j - len] != LLONG_MIN)
                    best = max(best, dp[j - len] + gain);
                knapsack_relax(dp[j], 0, best);
                best -= w;
            }
        }
    }
}
#endif
