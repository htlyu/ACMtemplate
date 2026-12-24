// 同义词与反义词（CF766D）。读 n,m,q、n 个单词和 m 个断言，输出是否接受。
// 1 表示同义，2 表示反义。随后 q 次询问每对词的关系，未知输出 3。
#include <bits/stdc++.h>
using namespace std;

#define int long long

struct RelationDsu {
    int k;
    struct Node {
        int p = -1, d = 0;
    };
    vector<Node> t;
    RelationDsu(int n, int k) : k(k), t(n + 1) {}

    int sub(int x, int y) const { return x - y + (x < y ? k : 0); }
    pair<int, int> find(int x) {
        auto& [p, d] = t[x];
        if (p < 0) return {x, 0};
        auto [r, v] = find(p);
        return {p = r, d = sub(d, k - v)};
    }
    int relation(int x, int y) {
        auto [a, u] = find(x);
        auto [b, v] = find(y);
        return a == b ? sub(u, v) : -1;
    }
    bool unite(int x, int y, int w) {
        assert(0 <= w && w < k);
        auto [a, u] = find(x);
        auto [b, v] = find(y);
        w = sub(w, sub(u, v));
        if (a == b) return !w;
        if (t[a].p < t[b].p) swap(a, b), w = sub(0, w);
        t[b].p += t[a].p;
        t[a] = {b, w};
        return true;
    }
};

// 主程序
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, q;
    cin >> n >> m >> q;
    RelationDsu d(n, 2);
    map<string, int> id;
    string a, b;
    for (int i = 1; i <= n; ++i) {
        cin >> a;
        id[a] = i;
    }
    while (m--) {
        int t;
        cin >> t >> a >> b;
        cout << (d.unite(id.at(a), id.at(b), t - 1) ? "YES" : "NO") << '\n';
    }
    while (q--) {
        cin >> a >> b;
        int r = d.relation(id.at(a), id.at(b));
        cout << (r == -1 ? 3 : r + 1) << '\n';
    }
}
