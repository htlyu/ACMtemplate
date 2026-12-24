// 输入 n,q、正跳距数组与操作。0 i v 修改跳距，1 i 询问从 i 跳出数组的次数。
// 每步从 i 到 i+a[i]，下标从 1 开始。
#include <bits/stdc++.h>
using namespace std;

#define int long long

struct JumpForest {
    struct Node {
        int32_t c[2]{}, p = 0, rank = 1;
    };
    vector<Node> t;
    int to(int i, int v) const {
        assert(v > 0);
        return v >= ssize(t) - i ? 0 : i + v;
    }
    explicit JumpForest(const vector<int>& a) {
        if (ssize(a) - 1 > INT32_MAX) throw length_error("JumpForest");
        t.resize(a.size());
        for (int i = 1; i < ssize(a); ++i) t[i].p = -to(i, a[i]);
    }
    void rotate(int x) {
        // 实链中序下标递减。rank 只计左树与自身，换右儿子时不变。
        int y = t[x].p, z = t[y].p, d = x < y, b = t[x].c[!d];
        if (z > 0) t[z].c[y < z] = x;
        t[x].p = z;
        t[y].p = x;
        t[b].p = y;
        t[y].c[d] = b;
        t[x].c[!d] = y;
        if (d)
            t[x].rank += t[y].rank;
        else
            t[y].rank -= t[x].rank;
    }
    void splay(int x) {
        while (t[x].p > 0) {
            int y = t[x].p, z = t[y].p;
            if (z > 0) rotate((x < y) == (y < z) ? y : x);
            rotate(x);
        }
    }
    pair<int, int> access(int x) {
        int p = 0, n = 0;
        for (int u = x; u; u = -t[u].p) {
            splay(u);
            n += t[u].rank;
            t[exchange(t[u].c[1], p)].p = -u;
            t[p].p = u;
            p = u;
        }
        return {p, n};
    }
    int jumps(int x) { return access(x).second; }
    void set(int i, int v) {
        splay(i);
        auto& a = t[i];
        t[a.c[0]].p = a.p;
        tie(a.c[0], a.rank) = access(to(i, v));
        ++a.rank;
        t[a.c[0]].p = i;
        a.p = 0;
    }
};

// 主程序
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; ++i) cin >> a[i];
    JumpForest forest(a);
    while (q--) {
        int op, i, v;
        cin >> op >> i;
        if (op == 0) {
            cin >> v;
            forest.set(i, v);
        } else
            cout << forest.jumps(i) << '\n';
    }
}
