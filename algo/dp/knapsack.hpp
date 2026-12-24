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
