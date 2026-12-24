// 读 n、点权和 n-1 条无向边。任选根，输出各点到根的距离加权和的最大值。
#include <bits/stdc++.h>
using namespace std;

#define int long long
using i128 = __int128_t;
using u128 = __uint128_t;

inline vector<i128> reroot_distances(const vector<vector<int>>& g,
                                     const vector<int>& w = {}) {
    if (g.size() <= 1) return {0};
    vector<pair<int32_t, int32_t>> q;
    q.reserve(g.size());
    q.emplace_back(1, 0);
    for (int i = 0; i < ssize(q); i++) {
        auto [u, p] = q[i];
        for (int v : g[u])
            if (v != p) q.emplace_back(v, u);
    }
    vector<i128> a(g.size());
    u128 sum = 0;
    for (auto [u, p] : views::reverse(q)) {
        a[u] += w.empty() ? 1 : w[u];
        if (!p) break;
        a[p] += a[u];
        sum += a[u];
    }
    u128 total = exchange(a[1], sum);
    for (auto [u, p] : q | views::drop(1)) a[u] = a[p] + total - 2 * a[u];
    return a;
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
    int n;
    cin >> n;
    vector<int> w(n + 1);
    for (int i = 1; i <= n; ++i) cin >> w[i];
    vector<vector<int>> g(n + 1);
    for (int i = 1; i < n; ++i) {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    auto ans = reroot_distances(g, w);
    cout << to_decimal(*max_element(ans.begin() + 1, ans.end())) << '\n';
}
