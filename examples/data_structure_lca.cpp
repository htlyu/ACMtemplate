// 输入 n,q 和 q 条操作，初始均为孤点。link x y 将另一个树的根 x 接到 y 下。
// cut x 断开父边，lca x y 输出当前根下的最近公共祖先，不连通为 0。
#include <bits/stdc++.h>
using namespace std;

#define int long long

struct DynamicLca {
    struct Node {
        int32_t c[2]{}, parent = 0;
    };
    vector<Node> tr;
    explicit DynamicLca(int n) {
        if (n > INT32_MAX) throw length_error("DynamicLca");
        tr.resize(n + 1);
    }
    // 只有父亲也指回 x 时才在同一棵辅助树内。
    int aux(int x) const {
        int y = tr[x].parent;
        return tr[y].c[0] == x || tr[y].c[1] == x ? y : 0;
    }
    void rotate(int x) {
        int y = tr[x].parent, z = tr[y].parent, d = tr[y].c[1] == x, w = tr[x].c[!d];
        if (aux(y)) tr[z].c[tr[z].c[1] == y] = x;
        tr[x].parent = z, tr[y].parent = x;
        tr[x].c[!d] = y, tr[y].c[d] = w;
        if (w) tr[w].parent = y;
    }
    void splay(int x) {
        while (int y = aux(x)) {
            if (int z = aux(y)) rotate((tr[y].c[1] == x) == (tr[z].c[1] == y) ? y : x);
            rotate(x);
        }
    }
    int access(int x) {
        int p = 0;
        for (; x; x = tr[x].parent) {
            splay(x);
            tr[x].c[1] = p;
            p = x;
        }
        return p;
    }
    int lca(int x, int y) {
        int p = access(x), q = access(y);
        return p == q || tr[p].parent ? q : 0;
    }
    bool link(int x, int y) {
        if (lca(x, y) || tr[x].parent || tr[x].c[0]) return false;
        tr[x].parent = y;
        return true;
    }
    bool cut_parent(int x) {
        splay(x);
        int y = exchange(tr[x].c[0], 0), p = exchange(tr[x].parent, 0);
        // 左树是同一实链上的祖先，继承原来的虚父。
        if (y) tr[y].parent = p;
        return y || p;
    }
};

// 主程序
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    DynamicLca tree(n);
    while (q--) {
        string op;
        int x, y;
        cin >> op >> x;
        if (op == "cut")
            tree.cut_parent(x);
        else {
            cin >> y;
            if (op == "link")
                tree.link(x, y);
            else
                cout << tree.lca(x, y) << '\n';
        }
    }
}
