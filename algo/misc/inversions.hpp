#ifndef ACM_MISC_INVERSIONS
#define ACM_MISC_INVERSIONS
inline int count_inversions(vector<int>& a) {
    int n = ssize(a) - 1, ans = 0;
    if (n < 2) return 0;
    auto b = make_unique_for_overwrite<int[]>(n);
    auto solve = [&](auto&& self, int* x, int n) -> void {
        int i = 1;
        for (int p = 0; i < n && x[i] <= x[i - 1]; i++) {
            if (x[i] < x[i - 1]) p = i;
            ans += p;
        }
        reverse(x, x + i);
        int start = ans;
        for (; i < n && (n <= 48 || ans - start <= n / 32); ++i) {
            int v = x[i], j = i;
            while (j && x[j - 1] > v) x[j] = x[j - 1], --j;
            x[j] = v;
            ans += i - j;
        }
        if (i >= n) return;
        // 先把有符号数整体平移到非负区间，整除就是下取整。
        int cut = accumulate(x, x + n, i128(n) << 63) / n + LLONG_MIN;
        int p = 0;
        for (int i = 0; i < n; ++i) {
            int v = x[i], z = v <= cut;
            // 两边都写下一格，只推进实际所属的一边。
            x[p] = b[i - p] = v;
            ans += z * (i - p);
            p += z;
        }
        copy_n(b.get(), n - p, x + p);
        self(self, x, p);
        self(self, x + p, n - p);
    };
    solve(solve, a.data() + 1, n);
    return ans;
}
#endif
