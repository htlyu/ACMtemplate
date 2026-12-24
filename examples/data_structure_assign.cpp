// 初始 n 天均为工作日，读 q 次 l r t。t 为 1 设为休息日，2 设为工作日。
// 每次修改后输出剩余工作日数（CF915E）。
#include <bits/stdc++.h>
using namespace std;

#define int long long
using u64 = unsigned long long;

struct BinaryAssignTree {
    struct Node {
        int m, s, a, b;
    };
    vector<Node> tr{{}};
    int n, root, spare = 0;
    // 废弃子树先串根，复用根时才把两个孩子串回去。
    void drop(int p) {
        if (p > 0) tr[p].m = exchange(spare, p);
    }
    explicit BinaryAssignTree(int n, int initial = 1) : n(n), root(-initial) {}
    // 负编号直接记翻转位置。交错和的符号即翻转奇偶。
    int sign(int p) const { return p > 0 ? tr[p].s : -p; }
    int mix(int x, int y) const { return x > 0 ? x - y : x + y; }
    int split(int l, int r) const { return r & -bit_floor((u64)(l ^ r)); }
    void assign(int x, int y, int v) {
        assert(v == 0 || v == 1);
        bool end = y < n;
        y += end;
        // u,w 是仍在本段的两条边界，0 表示没有。d 是 v 异或本段之前的原值。
        auto go = [&](auto&& self, int p, int u, int w, int d) -> int {
            if (!u && !w) return drop(p), 0;
            auto [m, s, a, b] = p > 0 ? tr[p] : Node{-p, -p, 0, 0};
            int l = p > 0 ? m & (m - 1) : m, r = p > 0 ? m | (m - 1) : m;
            if (!p || (x <= l && r <= y)) {
                drop(a);
                drop(b);
                m = split(x, y);
                a = d ? -u : 0;
                b = (d ^ (s > 0)) ? -w : 0;
            } else {
                m = split(min(l, u ? u : w), max(r, w ? w : u));
                if (r < m) a = exchange(p, 0), b = 0;
                if (l >= m) b = exchange(p, 0), a = 0;
                // 右侧需要左侧更新前的奇偶。
                int e = d ^ (sign(a) > 0);
                if (x < m) a = self(self, a, u, w < m ? w : 0, d);
                if (y >= m) b = self(self, b, u >= m ? u : 0, w, e);
            }
            if (!a || !b) {
                if (p > 0) tr[p] = {}, drop(p);
                return a + b;
            }
            if (p <= 0 && spare) {
                p = spare;
                spare = tr[p].m;
                drop(tr[p].a);
                drop(tr[p].b);
            }
            if (p <= 0) p = tr.size(), tr.emplace_back();
            tr[p] = {m, mix(sign(a), sign(b)), a, b};
            return p;
        };
        root = go(go, root, x, end ? y : 0, v);
    }
    int take(int p, int x) const {
        if (p <= 0) return -p <= x ? -p : 0;
        auto [m, s, a, b] = tr[p];
        if (x < m) return take(a, x);
        return mix(sign(a), take(b, x));
    }
    int prefix(int x) const {
        int s = x == n ? sign(root) : take(root, x);
        return s > 0 ? x - s + 1 : -s;
    }
    int total() const { return prefix(n); }
    int sum(int l, int r) const { return prefix(r) - prefix(l - 1); }
};

// 主程序
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    BinaryAssignTree tree(n);
    while (q--) {
        int l, r, t;
        cin >> l >> r >> t;
        tree.assign(l, r, t - 1);
        cout << tree.total() << '\n';
    }
}
