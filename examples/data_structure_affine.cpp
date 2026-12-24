// 动态树路径仿射更新。输入 n,q 和树的 n-1 条边，点权初始为 1，模 51061。
// + x y v 路径加，* x y v 路径乘，/ x y 查询和，- x y u v 将边 xy 换为 uv。
#include <bits/stdc++.h>
using namespace std;

#define int long long
using u64 = unsigned long long;
using i128 = __int128_t;
using u128 = __uint128_t;

enum class LinkCutKind { Sum, Xor, Min };
template <LinkCutKind K = LinkCutKind::Sum> struct LinkCutTree {
    static constexpr bool sum = K == LinkCutKind::Sum;
    using A = conditional_t<sum, i128, int>;
    using Tag = conditional_t<sum, u64, bool>;
    struct Node {
        A a = 0;
        Tag m = 1, b = 0;
        bool reversed = false, hi = false;
        // 正父是辅助树边，负父是实链顶端的虚父。
        int32_t c[2]{}, parent = 0, n = 1, all = 1;
        int v = 0;
        // 斜率按低 65 位符号扩展，截距只需低 64 位。
        u128 slope() const { return m - (u128(hi) << 64); }
    };
    vector<Node> tr;
    int mod;
    explicit LinkCutTree(int n, int m = 0) : mod(m) {
        if (n > INT32_MAX) throw length_error("LinkCutTree");
        assert(m >= 0 && (sum || !m));
        tr.resize(n + 1);
        tr[0].n = tr[0].all = 0;
        if constexpr (K == LinkCutKind::Min) tr[0].a = LLONG_MAX;
    }
    explicit LinkCutTree(const vector<int>& a, int m = 0)
        : LinkCutTree(max(0LL, ssize(a) - 1LL), m) {
        for (int i = 1; i < ssize(a); ++i) tr[i].a = tr[i].v = input(a[i]);
    }
    void pull(int x) {
        auto &t = tr[x], &l = tr[t.c[0]], &r = tr[t.c[1]];
        t.n = l.n + 1 + r.n;
        t.a = sum                     ? l.a + t.v + r.a
              : K == LinkCutKind::Min ? min<A>({l.a, t.v, r.a})
                                      : l.a ^ t.v ^ r.a;
    }
    int input(int x) const {
        if (!mod) return x;
        x %= mod;
        return x < 0 ? x + mod : x;
    }
    u128 norm(u128 x) const {
        if (!mod || x < (u64)mod) return x;
        return x >> 64 ? x % mod : (u64)x % mod;
    }
    void apply(int x, u128 m, u128 b) {
        auto& t = tr[x];
        // 非模先减掉 n 个旧基准值，乘斜率后再补 n 个新基准值。
        u128 d = mod ? (t.a > LLONG_MAX ? norm(t.a) : t.a) : t.a - u128(t.n) * t.v;
        t.v = norm(t.v * m + b);
        if (t.n == 1) {
            t.a = t.v;
            return;
        }
        t.a = norm(d * m + u128(t.n) * (mod ? b : u128(t.v)));
        u128 z = norm(t.slope() * m);
        t.m = z, t.hi = z >> 64 & 1;
        t.b = norm(t.b * m + b);
    }
    void push(int x) {
        auto& t = tr[x];
        if (exchange(t.reversed, false)) {
            swap(t.c[0], t.c[1]);
            for (int v : t.c)
                if (v) tr[v].reversed ^= 1;
        }
        if constexpr (sum)
            if (t.m != 1 || t.b || t.hi) {
                for (int v : t.c)
                    if (v) apply(v, t.slope(), t.b);
                t.m = 1, t.hi = false, t.b = 0;
            }
    }
    void rotate(int x) {
        auto& a = tr[x];
        int y = a.parent;
        auto& b = tr[y];
        int z = b.parent, d = b.c[1] == x, w = a.c[!d];
        if (z > 0) tr[z].c[tr[z].c[1] == y] = x;
        a.parent = z, b.parent = x;
        if (w) tr[w].parent = y;
        a.c[!d] = y, b.c[d] = w;
        // x 接管整块，y 失去 x，收回中间的 w。
        a.all = exchange(b.all, b.all - a.all + tr[w].all);
        a.n = b.n, a.a = b.a;
        pull(y);
    }
    Node& splay(int x) {
        auto& a = tr[x];
        if (a.parent <= 0) push(x);
        while (a.parent > 0) {
            int y = a.parent, z = tr[y].parent;
            // 更上层的整块未改变，只推本轮旋转涉及的点。
            if (z > 0) push(z);
            push(y);
            push(x);
            if (z > 0) rotate((tr[y].c[1] == x) == (tr[z].c[1] == y) ? y : x);
            rotate(x);
        }
        return a;
    }
    int access(int x, bool flip = false) {
        int p = 0;
        for (; x; x = -tr[x].parent) {
            auto& t = splay(x);
            int v = exchange(t.c[1], p);
            if (v) tr[v].parent = -x;
            if (p) tr[p].parent = x;
            if (v || p) pull(x);
            p = x;
        }
        tr[p].reversed = flip;
        return p;
    }
    int make_root(int x) { return access(x, true); }
    // q 已含整条路径。不连通时撤销 p 上尚未传播的翻转。
    int expose(int x, int y, bool flip = true) {
        int p = access(x, flip), q = access(y);
        if (p == q || tr[p].parent) return q;
        tr[p].reversed = false;
        return 0;
    }
    int lca(int x, int y) { return expose(x, y, false); }
    bool connected(int x, int y) { return lca(x, y); }
    bool link(int x, int y) {
        int p = access(x), q = access(y);
        if (p == q || tr[p].parent) return false;
        tr[p].reversed = true;
        auto& t = splay(x);
        t.c[0] = q;
        tr[q].parent = x;
        t.all += tr[q].all;
        pull(x);
        return true;
    }
    bool cut_parent(int x) {
        if (access(x) != x) splay(x);
        int u = exchange(tr[x].c[0], 0);
        if (!u) return false;
        tr[u].parent = 0;
        tr[x].all -= tr[u].all;
        pull(x);
        return true;
    }
    bool cut(int x, int y) { return path_size(x, y) == 2 && cut_parent(y); }
    void set(int x, int v) {
        splay(x).v = input(v);
        pull(x);
    }
    int get(int x) { return splay(x).v; }
    optional<A> query(int x, int y) {
        if (int u = expose(x, y)) return norm(tr[u].a);
        return {};
    }
    bool path_affine(int x, int y, int m, int b)
        requires(sum)
    {
        int p = expose(x, y);
        if (p) apply(p, input(m), input(b));
        return p;
    }
    bool path_add(int x, int y, int v)
        requires(sum)
    {
        return path_affine(x, y, 1, v);
    }
    int find_root(int x) {
        x = access(x);
        while (tr[x].c[0]) push(x = tr[x].c[0]);
        splay(x);
        return x;
    }
    int path_size(int x, int y) { return tr[expose(x, y)].n; }
    int component_size(int x) { return tr[access(x)].all; }
    int subtree_size(int x) {
        auto& t = splay(x);
        return t.all - tr[t.c[0]].all;
    }
    optional<int> edge_product(int x, int y) {
        int p = expose(x, y);
        if (tr[p].n != 2) return {};
        int a = tr[p == x ? y : x].all;
        return a * (tr[p].all - a);
    }
};
using LinkCutXor = LinkCutTree<LinkCutKind::Xor>;
using LinkCutMin = LinkCutTree<LinkCutKind::Min>;

// 主程序
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    LinkCutTree tree(vector<int>(n + 1, 1), 51061);
    for (int i = 1; i < n; ++i) {
        int u, v;
        cin >> u >> v;
        tree.link(u, v);
    }
    while (q--) {
        char op;
        int x, y, u, v;
        cin >> op >> x >> y;
        if (op == '-') {
            cin >> u >> v;
            tree.cut(x, y);
            tree.link(u, v);
        } else if (op == '/') {
            cout << static_cast<int>(*tree.query(x, y)) << '\n';
        } else {
            cin >> v;
            if (op == '+')
                tree.path_add(x, y, v);
            else
                tree.path_affine(x, y, v, 0);
        }
    }
}
