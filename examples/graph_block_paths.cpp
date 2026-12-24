// 读 n m q、n 个点权及 m 条无向边。C u w 修改点权，A u v 求所有简单路径
// 上出现的最小点权，M u v 求必经点数（含端点）。不连通时分别输出 NA 和 0。
#include <bits/stdc++.h>
using namespace std;

#define int long long

struct BlockCutPaths {
    int n;
    vector<int> id, pos, tree, end;
    vector<array<int, 2>> chain;
    BlockCutPaths(const vector<int>& a, const vector<array<int, 2>>& edges)
        : n(max<int>(0, ssize(a) - 1)), id(n + 1), pos(n + 1), tree(2 * n + 1) {
        vector<int> head(n + 1);
        for (auto e : edges)
            for (int u : e) ++head[u];
        for (int i = 1; i <= n; ++i) head[i] += head[i - 1] + 1;
        vector<int> adj(head[n] + 1);
        for (auto [u, v] : edges) adj[--head[u]] = v, adj[--head[v]] = u;
        // tree 前段顺存方点的父圆点，逆存候选分界。后段存未归组的圆点。
        int m = 0, l = 0, t = n;
        for (int s = 1; s <= n; ++s)
            for (int u = pos[s] ? 0 : s; u;) {
                if (!pos[u]) tree[n + (pos[u] = ++l)] = u;
                if (int v = adj[head[u]++]) {
                    if (pos[v])
                        while (tree[t] > pos[v]) ++t;
                    else
                        tree[--t] = pos[u], id[v] = u, u = v;
                    continue;
                }
                int v = id[u];
                if (v && tree[t] == pos[v]) {
                    tree[++m] = v;
                    ++t;
                    while (l >= pos[u]) id[tree[n + l--]] = m;
                }
                u = v;
            }

        vector<int>().swap(adj);
        head.assign(m + 1, 0);
        end.resize(m + 2);
        // 方点按子先父后编号。超过先前儿子总大小时，改选这条重边。
        for (int i = 1; i <= m; ++i) {
            int p = id[tree[i]];
            if (++end[i] > end[p] && p) head[p] = i;
            end[p] += end[i];
        }
        // 整条链连续编号，head 从重儿子改作新编号。
        chain.resize(m + 1);
        for (int i = m, k = 0; i; --i)
            for (int t = k + 1, j = i; j && end[j]; j = exchange(head[j], k)) {
                chain[++k] = {t, tree[j]};
                end[j] = 0;
            }
        end[0] = n;
        for (int i = 1; i <= n; ++i) ++end[id[i] = head[id[i]]];
        partial_sum(end.begin(), end.end(), end.begin());
        for (int i = 1; i <= n; ++i) tree[pos[i] = --end[id[i]]] = a[i];
        for (int i = n - 1; i > 0; --i) tree[i] = min(tree[2 * i], tree[2 * i + 1]);
    }
    // 逐段给出路径上的方点，返回最高圆点。跨分量返回 0。
    int path(int u, int v, auto visit) const {
        for (;;) {
            if (id[u] > id[v]) swap(u, v);
            int x = id[u], y = id[v], t = chain[y][0];
            if (x >= t) {
                if (x < y) v = chain[x + 1][1];
                visit(x + (u == v), y + 1);
                return u == v ? u : chain[x][1];
            }
            visit(t, y + 1);
            v = chain[t][1];
        }
    }
    int mandatory(int u, int v) const {
        int d = 1;
        return path(u, v, [&](int l, int r) { d += r - l; }) ? d : 0;
    }
    void set(int u, int w) {
        for (int i = pos[u]; i && tree[i] != w; i /= 2) {
            tree[i] = w;
            w = min(w, tree[i ^ 1]);
        }
    }
    optional<int> minimum(int u, int v) const {
        int ans = LLONG_MAX;
        int a = path(u, v, [&](int l, int r) {
            for (l = end[l], r = end[r]; l < r; l /= 2, r /= 2) {
                if (l & 1) ans = min(ans, tree[l++]);
                if (r & 1) ans = min(ans, tree[--r]);
            }
        });
        if (!a) return nullopt;
        return min(ans, tree[pos[a]]);
    }
};

// 主程序
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, q;
    cin >> n >> m >> q;
    vector<int> w(n + 1);
    for (int i = 1; i <= n; ++i) cin >> w[i];
    vector<array<int, 2>> edges(m);
    for (auto& [u, v] : edges) cin >> u >> v;
    BlockCutPaths paths(w, edges);
    while (q--) {
        char op;
        int u, v;
        cin >> op >> u >> v;
        if (op == 'C')
            paths.set(u, v);
        else if (op == 'M')
            cout << paths.mandatory(u, v) << '\n';
        else {
            auto ans = paths.minimum(u, v);
            if (ans)
                cout << *ans << '\n';
            else
                cout << "NA\n";
        }
    }
}
