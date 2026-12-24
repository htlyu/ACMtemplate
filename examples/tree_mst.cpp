// 读 n,m 和 m 条带权无向边。输出最小生成树权值和，不连通输出 orz。
#include <bits/stdc++.h>
using namespace std;

#define int long long
using i128 = __int128_t;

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

inline optional<i128> boruvka(int n, const vector<array<int, 3>>& edges) {
    if (ssize(edges) < n - 1) return nullopt;
    vector<int> p(n + 1, LLONG_MAX), w = p;
    i128 sum = 0;
    for (int k = n; k > 1;) {
        // 首轮用 p 作邻块。每轮清掉的 k 个权值槽，正好容纳下轮两表。
        int* to = k == n ? p.data() : w.data() + k;
        for (auto [u, v, x] : edges) {
            if (k < n) u = -p[u], v = -p[v];
            if (u == v) continue;
            if (x <= w[u]) to[u] = v, w[u] = x;
            if (x <= w[v]) to[v] = u, w[v] = x;
        }
        int m = 0;
        for (int i = 1; i <= k; i++) {
            int v = to[i], x = exchange(w[i], LLONG_MAX);
            if (v == LLONG_MAX) return nullopt;
            if (to[v] == i)
                to[i] = --m;
            else
                sum += x;
        }
        if (m == -1) break;
        for (int i = 1; i <= k; i++) {
            int u = i, v = i;
            while (to[u] > 0) u = to[u];
            while (to[v] > 0) v = exchange(to[v], to[u]);
        }
        if (k < n)
            for (int i = 1; i <= n; i++) p[i] = to[-p[i]];
        k = -m;
    }
    return sum;
}

// 主程序
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    vector<array<int, 3>> edges(m);
    for (auto& [u, v, w] : edges) cin >> u >> v >> w;
    auto cost = boruvka(n, edges);
    cout << (cost ? to_decimal(*cost) : "orz") << '\n';
}
