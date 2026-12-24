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

#ifndef ACM_DP_KNAPSACK_GROUP
#define ACM_DP_KNAPSACK_GROUP
inline void knapsack_group(vector<int>& dp, const vector<pair<int, int>>& items) {
    // 只保留一块旧值，容量从大到小处理，零体积也不会重复选。
    constexpr int B = 1024;
    int a[B];
    for (int r = ssize(dp); r > 0; r -= B) {
        int l = max(0LL, r - B);
        copy_n(dp.data() + l, r - l, a);
        for (auto [v, w] : items) {
            assert(v >= 0);
            for (int j = max(v, l); j < r; j++) knapsack_relax(a[j - l], dp[j - v], w);
        }
        copy_n(a, r - l, dp.data() + l);
    }
}
#endif
