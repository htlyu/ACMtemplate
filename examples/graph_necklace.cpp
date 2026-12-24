// CF1361C。读 n 对 20 位非负整数，每对已有连线，再两两配对成环。
// 最大化所有新连线两端相同的低位数 k。输出 k 及依次经过的 2n 个珍珠编号。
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
    vector<array<int, 2>> pairs(n);
    for (auto& [u, v] : pairs) cin >> u >> v;
    auto check = [&](int k) {
        vector<int> id(1LL << k);
        int count = 0, mask = (1LL << k) - 1;
        auto edges = pairs;
        for (auto& edge : edges)
            for (int& x : edge) {
                int& label = id[x & mask];
                if (!label) label = ++count;
                x = label;
            }
        return euler_path(count, edges, false, true);
    };
    int l = 0, r = 20;
    while (l < r) {
        int mid = (l + r + 1) / 2;
        if (check(mid))
            l = mid;
        else
            r = mid - 1;
    }
    cout << l << '\n';
    auto trail = check(l);
    for (int id : trail->edges) {
        int a = abs(id) * 2 - 1, b = a + 1;
        if (id < 0) swap(a, b);
        cout << a << ' ' << b << ' ';
    }
    cout << '\n';
}
