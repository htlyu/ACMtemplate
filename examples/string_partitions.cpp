// 读字符串，依次交替取最左、最右字符拼成新串。
// 输出新串划分为若干非空偶回文串的方案数模 1000000007。
#include <bits/stdc++.h>
using namespace std;

#define int long long

inline int even_palindrome_partitions(string_view s, int mod) {
    assert(mod > 0);
    int n = s.size();
    if (n % 2 || mod == 1) return 0;
    if (n > INT32_MAX) throw length_error("even_palindrome_partitions");
    vector<int32_t> a(n + 1);
    for (int i = 1, c = 0, r = 0; i < n; ++i) {
        int k = i < r ? min<int>(a[2 * c - i], r - i) : 0;
        while (k < i && i + k < n && s[i - k - 1] == s[i + k]) ++k;
        a[i] = k;
        if (i + k > r) c = i, r = i + k;
    }
    struct Group {
        int32_t d, len, next;
    };
    vector<Group> t(n / 2 + 1);
    vector<int> dp(n / 2 + 1), sum(n / 2 + 1);
    dp[0] = 1;
    auto add = [&](int x, int y) { return x >= mod - y ? x - (mod - y) : x + y; };
    for (int i = 1, x = 0, y = 0; i <= n / 2; ++i) {
        // 最早的两个未过期中心给出最长和次长偶回文，长度以字对计。
        while (x + a[x] < 2 * i) ++x;
        if (x == 2 * i) continue;
        y = max(y, x + 1);
        while (y + a[y] < 2 * i) ++y;
        int p = 2 * i - x, q = 2 * i - y, d = y - x, v = i - d;
        // 次长后缀同时是前缀，从它第一次结束的位置继承分组。
        while (q && t[v].len >= q) v = t[v].next;
        t[i] = q && t[v].d == d ? t[v] : Group{(int32_t)d, (int32_t)q, (int32_t)v};
        for (int u = i; p;) {
            auto [h, l, w] = t[u];
            int& z = sum[i - p];
            // 同一起点的前一回文恰为本回文的最长真回文前缀。
            z = add(dp[i - l - h], p > l + h ? z : 0);
            dp[i] = add(dp[i], z);
            u = w;
            p = l;
        }
    }
    return dp.back();
}

// 主程序
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s, t;
    cin >> s;
    for (int i = 0, j = ssize(s) - 1; i <= j; ++i, --j) {
        t.push_back(s[i]);
        if (i < j) t.push_back(s[j]);
    }
    cout << even_palindrome_partitions(t, 1000000007) << '\n';
}
