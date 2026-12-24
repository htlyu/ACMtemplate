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
