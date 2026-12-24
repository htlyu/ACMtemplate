// 糖果。读 n m 和 m 个条件 (k,a,b)，k 为 1..5 分别要求 a =、<、>=、>、<= b。
// 每人至少一颗，求最少总数，矛盾时输出 -1。
#include <bits/stdc++.h>
using namespace std;

#define int long long
using i128 = __int128_t;

// x[v] >= x[u] + w，w 非负。反向 DFS，分量内部只许零边。
inline optional<vector<int>> least_assignment(int n, const vector<array<int, 3>>& edges,
                                              int base = 0) {
    int m = ssize(edges), t = -2 * n - 2, top = 0;
    vector<int> h(n + 1, -1), nxt(m), low(n + 1), p(n + 1), x(n + 1, base);
    for (int i = 0; i < m; ++i) nxt[i] = exchange(h[edges[i][1]], i);
    for (int s = 1; s <= n; ++s) {
        if (low[s]) continue;
        int u = s;
        while (u) {
            if (!low[u]) low[u] = t += 2;
            int& i = h[u];
            if (i < 0) {
                int v = u;
                u = p[v];
                if (low[v] & 1)
                    p[v] = exchange(top, v);
                else {
                    while (top && low[top] >= low[v]) {
                        x[top] = x[v];
                        low[top] = 1;
                        top = p[top];
                    }
                    low[v] = 1;
                }
                continue;
            }
            auto [v, b, w] = edges[i];
            if (!low[v]) {
                p[v] = u;
                u = v;
                continue;
            }
            i = nxt[i];
            if (w && (low[v] < 0 || x[v] > LLONG_MAX - w)) return nullopt;
            low[u] = min(low[u], low[v] | 1);
            x[u] = max(x[u], x[v] + w);
        }
    }
    x[0] = 0;
    return x;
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

    int n, m;
    cin >> n >> m;
    vector<array<int, 3>> edges;
    while (m--) {
        int k, a, b;
        cin >> k >> a >> b;
        if (k == 1 || k == 2 || k == 5) edges.push_back({a, b, k == 2});
        if (k == 1 || k == 3 || k == 4) edges.push_back({b, a, k == 4});
    }
    auto x = least_assignment(n, edges, 1);
    if (!x)
        cout << "-1\n";
    else
        cout << to_decimal(accumulate(x->begin() + 1, x->end(), i128{})) << '\n';
}
