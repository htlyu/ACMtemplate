#ifndef ACM_GRAPH_MINIMUM_ONES
#define ACM_GRAPH_MINIMUM_ONES
// [l,r] 至少有 k 个 1，缺几个就选区间内最右的几个 0。
inline optional<vector<int>> minimum_ones(int n, const vector<array<int, 3>>& limits) {
    vector<int> a(n + 1), next(limits.size() + 1);
    for (int i = 1; i <= ssize(limits); ++i) {
        auto [l, r, k] = limits[i - 1];
        if (k > r - l + 1) return nullopt;
        if (k > 0) next[i] = exchange(a[r], i);
    }
    int t = 0;
    for (int r = 1; r <= n; ++r) {
        int i = a[r];
        a[++t] = r; // a[1..t] 存零位置，t <= r，不会覆盖后续桶头。
        for (; i; i = next[i]) {
            auto [l, b, k] = limits[i - 1];
            int cap = r - l + 1 - k;
            while (t > cap && a[t - cap] >= l) --t;
        }
    }
    for (int r = n; r; --r) {
        a[r] = a[t] != r;
        t -= !a[r];
    }
    return a;
}
#endif
