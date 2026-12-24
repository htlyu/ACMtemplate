// 读 n、m 与 m 条无向带权边 (u,v,w)。输出 1 到 n 可重复走边的最大异或和，不可达输出 -1。
#include <bits/stdc++.h>
using namespace std;

#define int long long
using u64 = unsigned long long;

inline optional<u64> max_xor_walk(int n, const vector<tuple<int, int, u64>>& edges,
                                  int source, int target) {
    vector<int> p(n + 1, -1);
    vector<u64> d(n + 1);
    auto find = [&](auto&& self, int u) -> int {
        if (p[u] < 0) return u;
        int v = p[u];
        p[u] = self(self, v);
        d[u] ^= d[v];
        return p[u];
    };
    for (auto [u, v, w] : edges) {
        int a = find(find, u), b = find(find, v);
        if (a == b) continue;
        if (p[a] > p[b]) swap(a, b);
        p[a] += p[b];
        p[b] = a;
        d[b] = d[u] ^ d[v] ^ w;
        if (p[a] == -n) break;
    }
    int s = find(find, source);
    if (find(find, target) != s) return nullopt;
    for (int u = 1; u <= n; ++u) find(find, u);
    p[s] = s;
    // 树边给出零，额外的边给出基本环。只收源所在块。
    vector<u64> row;
    for (auto [u, v, w] : edges)
        if (p[u] == s) {
            u64 x = d[u] ^ d[v] ^ w;
            if (!x) continue;
            for (u64 y : row) x = min(x, x ^ y);
            if (x) row.push_back(x);
            if (row.size() == 64) return ~0ULL;
        }
    u64 ans = d[source] ^ d[target];
    for (u64 x : row) ans = max(ans, ans ^ x);
    return ans;
}

// 主程序
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vector<tuple<int, int, u64>> edges(m);
    for (auto& [u, v, w] : edges) cin >> u >> v >> w;
    if (auto x = max_xor_walk(n, edges, 1, n))
        cout << *x << '\n';
    else
        cout << "-1\n";
}
