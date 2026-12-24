// 读 n l r 和 n 个非负整数。统计 [l,r] 中能写成这些数的非负整数组合的数。
#include <bits/stdc++.h>
using namespace std;

#define int long long
using u64 = unsigned long long;
using i128 = __int128_t;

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

    int n, l, r;
    cin >> n >> l >> r;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    cout << to_decimal(ResiduePaths(a).count(l, r)) << '\n';
}
