// 读 n,q、长度为 n 的数组和 q 个闭区间 [l,r]。
// 逐行输出询问区间内所有非空子数组的最小值之和。
#include <bits/stdc++.h>
using namespace std;

#define int long long
using i128 = __int128_t;
using u128 = __uint128_t;

inline vector<i128> subarray_minimum_sums(const vector<int>& a,
                                          const vector<array<int, 2>>& queries) {
    int n = ssize(a) - 1;
    vector<int> head(n + 1, -1), up(n + 1);
    vector<i128> ans(queries.size());
    for (int i = 0; i < ssize(queries); ++i) ans[i] = exchange(head[queries[i][1]], i);
    vector<u128> A(n + 2), B(n + 2);
    for (int d : {-1, 1}) {
        auto& s = d == 1 ? A : B;
        int end = d == 1 ? 0 : n + 1;
        for (int i = end + d; i >= 1 && i <= n; i += d) {
            int j = i - d;
            // 正扫时栈内存较小下标的前驱，出栈后改指刚使它出栈的位置。
            while (j != end && a[j] >= a[i]) j = exchange(up[j], i);
            up[i] = j;
            s[i] = s[i - d] + u128(a[i]) * abs(i - j);
            if (j != end) s[i] += s[j] - s[j - d];
            if (d < 0) continue;
            for (int k = head[i], next; k >= 0; k = next) {
                next = ans[k];
                // j<l 时 i 就是区间最小值。其余从 l 只沿出栈的正向指针走。
                int l = queries[k][0], p = j < l ? i : l;
                while (up[p] > p) p = exchange(up[p], max(up[p], up[up[p]]));
                int x = p - l, y = i - p;
                ans[k] = A[i] - A[p] - y * (A[p] - A[p - 1]) + B[l] - B[p] -
                         x * (B[p] - B[p + 1]) + u128(a[p]) * (x + 1) * (y + 1);
            }
        }
    }
    return ans;
}

inline string to_decimal(i128 x) {
    char s[40], *p = s + 40;
    constexpr int b = 1'000'000'000'000'000'000LL;
    // 每份余数加上 b 得 19 位。只留下后 18 位，最高的 1 由下一份覆盖。
    while (x != int64_t(x)) {
        to_chars(p - 19, p, b + abs(int64_t(x % b)));
        p -= 18, x /= b;
    }
    char a[20];
    return {copy_backward(a, to_chars(a, a + 20, int64_t(x)).ptr, p), s + 40};
}

// 主程序
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; ++i) cin >> a[i];
    vector<array<int, 2>> queries(q);
    for (auto& [l, r] : queries) cin >> l >> r;
    for (auto x : subarray_minimum_sums(a, queries)) cout << to_decimal(x) << '\n';
}
