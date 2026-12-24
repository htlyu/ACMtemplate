// 读 n 和一棵无根树，选根使不同构的有根子树种数最多。
// 输出最小的最优根编号，哈希判等有碰撞概率。
#include <bits/stdc++.h>
using namespace std;

#define int long long
using u64 = unsigned long long;

struct TreeHash {
    vector<int> parent, order;
    vector<u64> sub, all;
    static u64 mix(u64 x) {
        static const u64 seed = chrono::steady_clock::now().time_since_epoch().count();
        x += seed;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
        x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
        return x ^ (x >> 31);
    }
    explicit TreeHash(const vector<vector<int>>& g)
        : parent(max<size_t>(1, g.size())), sub(parent.size(), 1), all(parent.size()) {
        if (g.size() <= 1) return;
        order.reserve(g.size() - 1);
        order.push_back(1);
        for (int i = 0; i < ssize(order); ++i) {
            int u = order[i];
            for (int v : g[u])
                if (v != parent[u]) parent[v] = u, order.push_back(v);
        }
        for (int u : views::reverse(order))
            if (parent[u]) sub[parent[u]] += all[u] = mix(sub[u]);
        for (int u : order) {
            int p = parent[u];
            all[u] = sub[u] + (p ? mix(all[p] - all[u]) : 0);
        }
    }
    vector<int> distinct_subtrees() const {
        int n = order.size();
        if (!n) return {0};
        vector<int> a(n + 1, 1);
        a[0] = 0;
        int mask = bit_ceil(2ULL * n) - 1;
        vector<int> id(mask + 1);
        for (int u : views::reverse(order))
            if (int p = parent[u]) {
                a[p] += a[u];
                bool up = a[u] > n / 2;
                u64 h = up ? all[p] - mix(sub[u]) : sub[u];
                int j = h & mask;
                while (id[j] && sub[id[j]] != h) j = (j + 1) & mask;
                int& v = id[j];
                // 同形小侧互不相交。若当前小侧含根，同类必在后代，已全部处理。
                a[u] = 0;
                if (v) {
                    a[v] = 1;
                    a[u] = up ? -1 : 1;
                    a[1] -= !up;
                } else if (!up)
                    v = u;
            }
        for (int u : order) a[u] += a[parent[u]];
        return a;
    }
};

// 主程序
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<vector<int>> g(n + 1);
    for (int i = 1; i < n; ++i) {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    auto cnt = TreeHash(g).distinct_subtrees();
    cout << max_element(cnt.begin() + 1, cnt.end()) - cnt.begin() << '\n';
}
