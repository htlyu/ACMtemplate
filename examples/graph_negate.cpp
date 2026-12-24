// 读 n m k 和 m 条非负有向边，允许至多 k 次把一次过边费用取反。
// 输出 1 到 n 的最低费用，不可达输出 IMPOSSIBLE。
#include <bits/stdc++.h>
using namespace std;

#define int long long
using u64 = unsigned long long;

inline void min_plus_row(vector<int>& a, const vector<int>& b, int x) {
    if (x == LLONG_MAX) return;
    if (x >= 0) {
        int cap = LLONG_MAX - x;
        for (int j = 1; j < ssize(b); ++j) a[j] = min(a[j], x + min(cap, b[j]));
    } else {
        int low = LLONG_MIN - x;
        for (int j = 1; j < ssize(b); ++j)
            if (b[j] != LLONG_MAX) {
                if (b[j] < low) throw overflow_error("min-plus");
                a[j] = min(a[j], x + b[j]);
            }
    }
}

// 有向图，可含负边，无负环。
inline vector<vector<int>> floyd(int n, const vector<array<int, 3>>& edges) {
    vector d(n + 1, vector<int>(n + 1, LLONG_MAX));
    for (int i = 1; i <= n; ++i) d[i][i] = 0;
    for (auto [u, v, w] : edges) d[u][v] = min(d[u][v], w);
    for (int k = 1; k <= n; ++k)
        for (auto& row : d) min_plus_row(row, d[k], row[k]);
    return d;
}

inline vector<vector<int>> min_plus(const vector<vector<int>>& a,
                                    const vector<vector<int>>& b,
                                    vector<vector<int>> c = {}) {
    if (a.empty() || b.empty()) return {};
    if (c.empty()) c.assign(a.size(), vector<int>(b.back().size(), LLONG_MAX));

    for (int k = 1; k < ssize(b); ++k)
        if (!b[k].empty() && ranges::min(b[k]) != LLONG_MAX)
            for (int i = 1; i < ssize(a); ++i) min_plus_row(c[i], b[k], a[i][k]);
    return c;
}

inline vector<vector<int>> discount_paths(int n, const vector<array<int, 3>>& edges,
                                          int k) {
    auto d = floyd(n, edges);
    if (!k) return d;
    vector b(n + 1, vector<int>(n + 1, LLONG_MAX));
    for (auto [u, v, w] : edges)
        if (w > 0) b[u][v] = min(b[u][v], -w);
    for (int h = bit_width((u64)k) - 1; h >= 0; --h) {
        // 奇数次把一条取反边放在正中。没有取反的路径仍可沿用 d。
        auto e = k >> h & 1 ? min_plus(d, min_plus(b, d), d) : min_plus(d, d);
        if (e == d) break;
        d = move(e);
        // 只在第一次筛边。比至多一次的最优解贵，永远不必取反这条边。
        if (k >> h == 1)
            for (int i = 1; i <= n; ++i)
                for (int j = 1; j <= n; ++j)
                    if (d[i][j] != b[i][j]) b[i][j] = LLONG_MAX;
    }
    return d;
}

// 主程序
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, k;
    cin >> n >> m >> k;
    vector<array<int, 3>> edges(m);
    for (auto& [u, v, w] : edges) cin >> u >> v >> w;
    int d = discount_paths(n, edges, k)[1][n];
    if (d == LLONG_MAX)
        cout << "IMPOSSIBLE\n";
    else
        cout << d << '\n';
}
