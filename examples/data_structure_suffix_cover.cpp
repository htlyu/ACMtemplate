// 输入 n,q、数组和 q 个 l r x y。g(i,j) 为含 [i,j] 全部不同值的最短后缀左端点。
// i>j 时 g 为 0，输出 i 在 [l,r] 且 j 在 [x,y] 时 g 之和。
#include <bits/stdc++.h>
using namespace std;

#define int long long
using u64 = unsigned long long;
using i128 = __int128_t;
using u128 = __uint128_t;

// g(i,j) 为覆盖 [i,j] 内各值的最短后缀左端，i>j 时为零。
// 每问 (l,r,x,y) 求 i 在 [l,r]、j 在 [x,y] 内的 g 之和。
inline vector<i128> suffix_cover_sums(const vector<int>& a,
                                      const vector<array<int, 4>>& qs) {
    int n = max<int>(0, ssize(a) - 1), q = qs.size();
    if (!q) return {};
    vector<int> pre(n + 1), next(n + 1), link(2 * q);
    auto [lo, hi] = minmax_element(a.begin() + 1, a.end());
    if ((u64)*hi - *lo <= (u64)n) {
        for (int i = 1; i <= n; ++i) pre[i] = exchange(next[a[i] - *lo], i);
    } else {
        iota(next.begin() + 1, next.end(), 1LL);
        sort(next.begin() + 1, next.end(),
             [&](int i, int j) { return pair{a[i], i} < pair{a[j], j}; });
        for (int i = 2; i <= n; ++i) {
            int u = next[i - 1], v = next[i];
            if (a[u] == a[v]) pre[v] = u;
        }
    }
    // 未到的下标以 next 存事件表头，下一步才改成链表后继。
    fill(next.begin(), next.end(), -1);
    for (int i = 0; i < 2 * q; ++i) {
        auto [l, r, x, y] = qs[i / 2];
        link[i] = exchange(next[i & 1 ? x - 1 : y], i);
    }
    vector<i128> ans(q);
    auto solve = [&](auto zero) {
        using T = decltype(zero);
        vector<array<T, 4>> bit(n + 1);
        T change = 0, total = 0;

        for (int j = 1; j <= n; ++j) {
            // 维护末次出现位置链。删去 o 时，[p+1,o] 全部增加 k-o。
            int o = exchange(pre[j], j - 1);
            next[j - 1] = j;
            if (o) {
                int p = pre[o], k = next[o];
                change += (T)(o - p) * (k - o);
                next[p] = k;
                pre[k] = p;
                for (int x : {p, o}) {
                    T d = x == p ? k - o : o - k;
                    for (int i = x + 1; i <= n; i += i & -i) {
                        auto& [a, b, c, e] = bit[i];
                        a += d;
                        b += d * x;
                        c += d * (j - 1);
                        e += d * x * (j - 1);
                    }
                }
            }
            total += change;
            auto sum = [&](int r) {
                // 先精确除 2，模 2 的偶数次幂时 (2^k-1)/3*2+1 是 3 的逆元。
                T w = min(r, j), inv = T(-1) / 3 * 2 + 1;
                T z = w * (w + 1) / 2 * (3 * j + 2 - 2 * w) * inv;
                if (r >= j) return z + total;
                if (!change) return z;
                for (int i = r; i; i -= i & -i) {
                    auto [a, b, c, e] = bit[i];
                    z += (a * r - b) * j - c * r + e;
                }
                return z;
            };
            for (int e = next[j]; e >= 0; e = link[e]) {
                auto [l, r, x, y] = qs[e / 2];
                ans[e / 2] += (e & 1 ? -1 : 1) * (u128)(sum(r) - sum(l - 1));
            }
        }
    };
    // 每列至多 j²，前 n 项之和在 u64 内的最大 n。
    if (n <= 3810777)
        solve(u64{});
    else
        solve(u128{});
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
    vector<array<int, 4>> queries(q);
    for (auto& [l, r, x, y] : queries) cin >> l >> r >> x >> y;
    for (auto ans : suffix_cover_sums(a, queries)) cout << to_decimal(ans) << '\n';
}
