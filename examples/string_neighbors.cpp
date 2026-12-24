// 读 n,q、无向树边和点权。操作 1 u 让 u 的所有邻点加一，2 u v 让 u 减去 v，
// 3 u 输出所有邻点的异或和。本例的点权运算对 2^32 取模。
#include <bits/stdc++.h>
using namespace std;

#define int long long
using u64 = unsigned long long;

template <int Bits = 64> struct CarryTrie {
    static_assert(1 <= Bits && Bits <= 64);
    using Word = conditional_t<Bits <= 32, unsigned, u64>;
    static constexpr u64 mask = ~0ULL >> (64 - Bits);
    struct Node {
        Word x, s;
        // 叶为重数。分叉为 2*位号 + 奇偶 - 128*(零儿子+1)。
        int f;
        Word bit() const { return f < 0 ? Word(1) << ((f >> 1) & 63) : 0; }
        int child() const { return ~f >> 7; }
    };
    vector<Node> tr;
    int spare = 0;
    // 兄弟占一对，返回奇数槽。根 0 表空，内部可用第 0 槽。
    int make(Node a, Node b) {
        int p = spare;
        if (p)
            spare = tr[p].f;
        else {
            if (tr.size() >= UINT_MAX) throw length_error("CarryTrie");
            p = ssize(tr) + 1;
            tr.resize(p + 1);
        }
        tr[p - 1] = a;
        tr[p] = b;
        return p;
    }
    void drop(int p) { tr[p | 1].f = exchange(spare, p | 1); }
    Word sum(int p) const { return p ? tr[p].s : 0; }
    void join(int k, Node q, Word v = 1) {
        auto& p = tr[k];
        Word a = p.bit(), b = q.bit();
        if (a - 1 > b - 1) swap(p, q), swap(a, b);
        // 比 v 更低的位由祖先维护，孩子里的值允许过期。
        Word d = (p.x ^ q.x) & (a - v);
        if (d) {
            d &= -d;
            Node w{(p.x & (d - 1)) | d, p.s ^ q.s, (p.f ^ q.f) & 1};
            int i = bool(p.x & d);
            w.f += 2 * countr_zero(d) - 128 * (make(p, q) + i);
            tr[k] = w; // make 可能扩容，此时不可再读 p。
            return;
        }
        p.s ^= q.s;
        if (!a) {
            p.f += q.f;
            return;
        }
        p.f ^= q.f & 1;
        int u = p.child();
        if (a != b) return join(u ^ bool(q.x & a), q, 2 * a);
        int t = q.child();
        Node x = tr[t], y = tr[t ^ 1];
        drop(t);
        join(u, x, 2 * a);
        join(u ^ 1, y, 2 * a);
    }
    void merge(int& x, int& y) {
        assert(!x || x != y);
        if (!x) swap(x, y);
        if (y) {
            Node q = tr[y];
            drop(exchange(y, 0));
            join(x, q);
        }
    }
    void insert(int& p, Word x) {
        x &= mask;
        Node q{x, x, 1};
        if (p) return join(p, q);
        p = make({}, q);
    }
    int count(int p, Word x, Word v = 1) const {
        if (!p && v == 1) return 0;
        auto& t = tr[p];
        Word b = t.bit();
        if ((t.x ^ x) & mask & (b - v)) return 0;
        return b ? count(t.child() ^ bool(x & b), x, 2 * b) : t.f;
    }
    bool erase(int& p, Word x, Word v = 1) {
        if (!p && v == 1) return false;
        auto& t = tr[p];
        Word b = t.bit();
        if ((t.x ^ x) & mask & (b - v)) return false;
        if (b) {
            int q = t.child() ^ bool(x & b);
            if (!erase(q, x, 2 * b)) return false;
            if (!tr[q].f) {
                t.x = (t.x ^ (x & b)) | (tr[q ^ 1].x & -(2 * b));
                t.f = tr[q ^ 1].f;
                drop(q);
            } else
                t.f ^= 1;
        } else if (!--t.f && v == 1)
            drop(exchange(p, 0));
        t.s ^= x & mask;
        return true;
    }
    Word increment(int p, Word v = 1) {
        if (!p && v == 1) return 0;
        auto& t = tr[p];
        Word b = t.bit(), x = exchange(t.x, (t.x + v) & mask);
        Word d = (t.f & 1) ? (x ^ t.x) : 0;
        if (b && !(t.x & b)) {
            t.x = b;
            t.f ^= 128;
            d = (d & (2 * b - 1)) ^ increment(t.child(), 2 * b);
        }
        t.s ^= d;
        return d;
    }
};

template <int Bits = 64> struct NeighborhoodXor {
    CarryTrie<Bits> trie;
    // root 为正时 shift 是偏移，否则 -root 为孩子链首，shift 缓存孩子异或。
    vector<int> parent, root, link;
    vector<typename CarryTrie<Bits>::Word> base, shift;
    NeighborhoodXor(const vector<vector<int>>& g, const vector<u64>& a, int start = 1)
        : parent(g.size()), root(g.size()), link(g.size()), base(a.begin(), a.end()),
          shift(g.size()) {
        if (g.size() <= 1) return;
        base[0] = 0;
        // 未处理点借用 root 串成栈。
        while (start) {
            int u = start;
            start = exchange(root[u], 0);
            for (int v : g[u])
                if (v != parent[u]) {
                    parent[v] = u;
                    root[v] = exchange(start, v);
                    if (g[u].size() <= 16)
                        link[v] = -exchange(root[u], -v), shift[u] ^= base[v];
                    else
                        trie.insert(root[u], a[v]);
                }
        }
    }
    u64 value(int u) const {
        int p = parent[u];
        return (base[u] + (root[p] > 0 ? shift[p] : 0)) & trie.mask;
    }
    u64 query(int u) const {
        auto s = root[u] > 0 ? trie.sum(root[u]) : shift[u];
        return (s ^ value(parent[u])) & trie.mask;
    }
    void add(int u, u64 d) {
        int p = parent[u];
        auto x = exchange(base[u], base[u] + d);
        if (root[p] > 0)
            trie.erase(root[p], x + shift[p]), trie.insert(root[p], base[u] + shift[p]);
        else
            shift[p] ^= x ^ base[u];
    }
    void increment_neighbors(int u) {
        if (root[u] > 0)
            ++shift[u], trie.increment(root[u]);
        else {
            u64 s = 0;
            for (int v = -root[u]; v; v = link[v]) s ^= ++base[v];
            shift[u] = s;
        }
        if (parent[u]) add(parent[u], 1);
    }
};

// 主程序
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    vector<vector<int>> g(n + 1);
    for (int i = 1; i < n; ++i) {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    vector<u64> a(n + 1);
    for (int i = 1; i <= n; ++i) cin >> a[i];
    NeighborhoodXor<32> tree(g, a);
    while (q--) {
        int op, u;
        cin >> op >> u;
        if (op == 1)
            tree.increment_neighbors(u);
        else if (op == 2) {
            u64 v;
            cin >> v;
            tree.add(u, -v);
        } else
            cout << tree.query(u) << '\n';
    }
}
