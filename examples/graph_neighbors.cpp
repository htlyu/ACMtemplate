// 读 n 和两列长度 n-1 的序列 b、c，分别为相邻数的最小值、最大值，两列同步打乱。
// 输出任意可行的原数组，无解输出 -1。
#include <bits/stdc++.h>
using namespace std;

#define int long long

struct EulerPath {
    vector<int> vertices, edges; // 负边号表示逆向走无向边
};
inline optional<EulerPath> euler_path(int n, const vector<array<int, 2>>& edges,
                                      bool directed = false, bool circuit = false) {
    int m = ssize(edges);
    if (!m) return EulerPath{vector<int>(n > 0, 1), {}};
    EulerPath a{vector<int>(m + 1), vector<int>(m)};
    vector<int> head(n + 1), d(n + 1), rev(directed ? 0 : m + 1);
    auto next = [&](int e) -> int& { return e > 0 ? a.vertices[e] : rev[-e]; };
    for (int i = 1; i <= m; ++i) {
        auto [u, v] = edges[i - 1];
        next(i) = exchange(head[u], i);
        if (!directed) next(-i) = exchange(head[v], -i);
        ++d[u];
        --d[v];
    }
    int u = edges[0][0], odd = 0;
    for (int v = 1; v <= n; ++v) {
        int k = directed ? max(0LL, d[v]) : d[v] & 1;
        if (k) u = v;
        if ((odd += k) > (circuit ? 0 : 2 - directed)) return nullopt;
    }
    // 边表前端暂作栈，后端放成品。点表暂作正向后继表。
    int k = 0, r = m;
    while (k || head[u]) {
        if (int e = head[u]) {
            head[u] = exchange(next(e), m + 1);
            if (!directed && next(-e) == m + 1) continue;
            a.edges[k++] = e;
            u = edges[abs(e) - 1][e > 0];
        } else {
            e = a.edges[--r] = a.edges[--k];
            u = edges[abs(e) - 1][e < 0];
        }
    }
    if (r) return nullopt;
    a.vertices[0] = u;
    for (int e : a.edges) a.vertices[++r] = edges[abs(e) - 1][e > 0];
    return a;
}

// 主程序
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    if (n == 1) {
        cout << "0\n";
        return 0;
    }
    vector<array<int, 2>> edges(n - 1);
    for (auto& e : edges) cin >> e[0];
    for (auto& e : edges) cin >> e[1];
    map<int, int> ids;
    vector<int> values(1);
    auto compress = [&](int x) {
        auto [it, fresh] = ids.try_emplace(x, ssize(values));
        if (fresh) values.push_back(x);
        return it->second;
    };
    for (auto& [u, v] : edges) {
        if (u > v) {
            cout << "-1\n";
            return 0;
        }
        u = compress(u);
        v = compress(v);
    }
    auto path = euler_path(ssize(ids), edges);
    if (!path) {
        cout << "-1\n";
        return 0;
    }
    for (int u : path->vertices) cout << values[u] << ' ';
    cout << '\n';
}
