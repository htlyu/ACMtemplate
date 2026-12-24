// 读 n m 和 m 条 DAG 有向边。输出最大反链大小和两行长度 n 的 01 串，
// 分别表示一组最优方案和所有最优方案的并集。
#include <bits/stdc++.h>
using namespace std;

#define int long long

// 0 未访问，负数为活跃点的 low，正数为逆拓扑分量号。
template <signed_integral T = int> auto scc_ids(int n, auto next) {
    assert(n <= numeric_limits<T>::max());
    vector<T> p(n + 1), id(n + 1);
    int t = -n, cnt = 0, top = 0;
    for (int s = 1; s <= n; ++s) {
        for (int u = 0, v = s;; v = next(u)) {
            if (!v) {
                v = u;
                // 回溯时 p 的负号标记非根，随后复用为栈链接。
                u = abs(p[v]);
                if (p[v] < 0)
                    p[v] = exchange(top, v);
                else {
                    ++cnt;
                    while (top && id[top] >= id[v]) {
                        id[top] = cnt;
                        top = p[top];
                    }
                    id[v] = cnt;
                }
            }
            if (!id[v]) {
                p[v] = u;
                u = v;
                id[u] = t++;
            } else if (id[v] < id[u]) {
                p[u] = -abs(p[u]);
                id[u] = id[v];
            }
            if (!u) break;
        }
    }
    return pair{cnt, move(id)};
}

struct Antichain {
    int width = 0;
    vector<char> chosen, possible;
    Antichain(int n, const vector<array<int, 2>>& edges)
        : chosen(n + 1), possible(n + 1) {
        int t = n + 1;
        vector<vector<int>> g(t + 1);
        for (auto [u, v] : edges) g[u].push_back(v);
        vector<int> m(n + 1), p(n + 1, -1), q;
        for (int i = 1; i <= n; ++i) {
            m[0] = i;
            q.assign(1, 0);
            int y = 0;
            for (int k = 0; k < ssize(q) && !y; ++k) {
                int u = q[k];
                // 换掉原匹配行，或沿原图延长同一条可达边。
                for (int a : {m[u], u})
                    for (int v : g[a])
                        if (p[v] < 0) {
                            p[v] = a == u ? p[u] : u;
                            q.push_back(v);
                            if (!m[v]) {
                                y = v;
                                break;
                            }
                        }
            }
            // 失败时到达的右点构成闭集，之后任何增广路都不经过它们。
            if (!y) {
                ++width;
                chosen[i] = 1;
                continue;
            }
            while (y) m[y] = m[p[y]], y = p[y];
            for (int v : q) p[v] = -1;
        }

        // 失败的根和右点的匹配行就是源侧。未匹配右点归汇，补从汇出发的虚弧。
        for (int i = 1; i <= n; ++i) possible[i] = p[i] < 0, p[i] = 0;
        for (int i = 1; i <= n; ++i)
            if (m[i]) {
                p[m[i]] = i;
                chosen[m[i]] = !possible[i];
            } else
                m[i] = t;
        int h = n;
        auto id = scc_ids(t, [&](int u) {
                      if (u == t) return h ? h-- : 0LL;
                      if (g[u].empty()) return exchange(p[u], 0);
                      int v = g[u].back();
                      g[u].pop_back();
                      return m[v];
                  }).second;
        for (int i = 1; i <= n; ++i) {
            possible[i] &= id[i] != id[m[i]];
            chosen[i] &= possible[i];
        }
    }
};

// 主程序
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    vector<array<int, 2>> edges(m);
    for (auto& [u, v] : edges) cin >> u >> v;
    Antichain a(n, edges);
    cout << a.width << '\n';
    for (auto* mask : {&a.chosen, &a.possible}) {
        for (int i = 1; i <= n; ++i) cout << (mask->at(i) ? '1' : '0');
        cout << '\n';
    }
}
