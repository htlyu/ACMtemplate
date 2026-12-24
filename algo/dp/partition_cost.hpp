#ifndef ACM_DP_PARTITION_COST
#define ACM_DP_PARTITION_COST
inline i128 min_partition_cost(const vector<int>& cost) {
    assert(has_single_bit(cost.size()));
    u64 h = cost.size() / 2;
    if (!h) return 0;
    i128 n = bit_width(h);
    // 若全组的平均代价最低，任何分组都不会更便宜。
    u64 i = 1;
    while (i < 2 * h && cost[i] * n >= i128(popcount(i)) * cost.back()) ++i;
    if (i == 2 * h) return cost.back();
    auto solve = [&]<class T>(T) {
        vector<T> f(h, numeric_limits<T>::max());
        i128 ans = cost.back();
        for (u64 m = 1; m < h; m++) {
            // 若 m 已能拆成不更贵的若干组，含 m 的方案总可优先选用更小的组。
            if (f[m] > cost[m]) {
                f[m] = cost[m];
                u64 r = 2 * bit_floor(m) - 1 - m;
                for (u64 t = r; t; t = (t - 1) & r)
                    f[m + t] = min(f[m + t], f[t] + cost[m]);
            }
            ans = min(ans, i128(f[m]) + cost[2 * h - 1 - m]);
        }
        return ans;
    };
    // 高半的组费用只在 i128 答案中使用。
    int limit = LLONG_MAX / (n - 1);
    for (u64 i = 1; i < h; ++i)
        if (cost[i] < -limit || cost[i] > limit) return solve(i128{});
    return solve(0LL);
}
#endif
