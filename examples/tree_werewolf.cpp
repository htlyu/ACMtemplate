// IOI 2018 狼人，改为 1 起点编号的标准输入。读 n,m,q、无向边和询问 s,t,l,r。
// 从 s 只走编号 >= l 的点，变身后只走编号 <= r 的点到 t。每次输出 0 或 1。
#include <bits/stdc++.h>
using namespace std;

#define int long long
using u64 = unsigned long long;

template <class T> struct BasicFenwick {
    // 整数在同宽无符号类型里加减，允许中间块越界后抵消。
    using U = conditional_t<signed_integral<T>, make_unsigned<T>, type_identity<T>>::type;
    int n;
    vector<T> bit;
    explicit BasicFenwick(int n) : n(n), bit(n + 1) {}

    void add(int i, T v) {
        assert(1 <= i && i <= n);
        for (; i <= n; i += i & -i) bit[i] += U(v);
    }
    T sum(int i) const {
        U s = 0;
        for (; i > 0; i &= i - 1) s += bit[i];
        return s;
    }
    T sum(int l, int r) const { return l > r ? 0 : U(sum(r)) - sum(l - 1); }
    // 单点值非负，找首个前缀和达到 k 的位置，无解返回 n+1。
    int lower_bound(T k) const {
        int p = 0;
        for (int d = bit_floor((u64)n); d; d >>= 1)
            if (p + d <= n && bit[p + d] < k) k -= bit[p += d];
        return p + 1;
    }
};
using Fenwick = BasicFenwick<int>;

struct KruskalTree {
    struct Paths {
        int n, root;
        vector<int> parent, in, out, rev, top;
        explicit Paths(int m) : parent(m), in(m, 1), out(m), rev(m), top(m) { in[0] = 0; }
        // 建树时 rev 兼作并查集。0 未激活，负值的相反数是分量的重构根。
        int find(int u) { return rev[u] < 0 ? u : rev[u] = find(rev[u]); }
        void link(int p, int x) {
            if (x == p) return;
            parent[x] = p;
            in[p] += in[x];
            if (in[x] > in[top[p]]) swap(x, top[p]);
            // 换下来的轻儿子，先记它和之前轻儿子的总长。
            out[x] = in[p] - 1 - in[top[p]];
        }
        bool join(int u, int v, int p) {
            if ((u = find(u)) == (v = find(v))) return false;
            if (in[-rev[u]] < in[-rev[v]]) swap(u, v);
            link(p, -rev[u]);
            link(p, -rev[v]);
            rev[u] = -p;
            rev[v] = u;
            return true;
        }
        void finish(int r, const vector<int>& order = {}) {
            n = root = r;
            for (int i = 1; i < r; ++i)
                if (rev[i] < 0) link(r, -rev[i]);
            in[r] = 1;
            out[r] = top[r] = rev[1] = r;
            // 逆合并序，父区间已知。重儿子接左端，轻儿子从右向左排。
            for (int i = r - 1; i; --i) {
                int u = order.empty() ? i : order[i - 1], p = parent[u], s = in[u];
                top[u] = out[u] ? u : top[p];
                in[u] = out[u] ? out[p] - out[u] + 1 : in[p] + 1;
                out[u] = in[u] + s - 1;
                rev[in[u]] = u;
            }
            for (auto a : {&parent, &in, &out, &rev, &top}) a->resize(r + 1);
        }
        bool is_ancestor(int u, int v) const { return in[u] <= in[v] && in[v] <= out[u]; }
        int highest_ancestor(int u, auto ok) const {
            if (!ok(u)) return 0;
            while (parent[top[u]] && ok(parent[top[u]])) u = parent[top[u]];
            return *partition_point(rev.begin() + in[top[u]], rev.begin() + in[u],
                                    [&](int x) { return !ok(x); });
        }
        int lca(int u, int v) const {
            while (top[u] != top[v]) {
                if (in[u] < in[v]) swap(u, v);
                u = parent[top[u]];
            }
            return in[u] < in[v] ? u : v;
        }
    };
    int n;
    bool descending, vertex;
    vector<int> weight;
    Paths h;
    int key(int x) const { return descending ? ~x : x; }
    KruskalTree(int n, vector<array<int, 3>> edges, bool desc = false)
        : n(n), descending(desc), vertex(false),
          weight(n + min<int>(n, ssize(edges)) + 2), h(weight.size()) {
        int r = n + 1;
        ranges::sort(edges, {}, [&](auto e) { return key(e[2]); });
        for (int u = 1; u <= n; ++u) h.rev[u] = -u;
        for (auto [u, v, w] : edges)
            if (h.join(u, v, r)) weight[r++] = w;
        h.finish(r);
        weight.resize(r + 1);
    }
    KruskalTree(const vector<vector<int>>& g, const vector<int>& values,
                bool desc = false)
        : n(max<int>(0, ssize(values) - 1)), descending(desc), vertex(true),
          weight(n + 2), h(n + 2) {
        span order(weight.data(), n);
        iota(order.begin(), order.end(), 1LL);
        if (n && !is_sorted(values.begin() + 1, values.end()))
            ranges::sort(order, {}, [&](int u) { return values[u]; });
        if (desc) reverse(order.begin(), order.end());
        for (int u : order) {
            h.rev[u] = -u;
            for (int v : g[u])
                if (h.rev[v]) h.join(u, v, u);
        }
        h.finish(n + 1, weight);
        copy(values.begin(), values.end(), weight.begin());
    }
    int lca(int u, int v) const {
        int p = h.lca(u, v);
        return p == h.root ? 0 : p;
    }
    int component(int u, int limit, bool strict = false) const {
        return h.highest_ancestor(u, [&](int x) {
            return x != h.root && ((!vertex && x <= n) || key(weight[x]) < key(limit) ||
                                   (!strict && weight[x] == limit));
        });
    }
};

// 主程序
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, q;
    cin >> n >> m >> q;
    vector<vector<int>> g(n + 1);
    for (int i = 0; i < m; ++i) {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    vector<int> id(n + 1);
    iota(id.begin(), id.end(), 0LL);
    KruskalTree high(g, id, true), low(g, id);
    vector<array<int, 5>> events;
    vector<int> ans(q + 1);
    for (int i = 1; i <= q; ++i) {
        int s, t, l, r;
        cin >> s >> t >> l >> r;
        int u = high.component(s, l), v = low.component(t, r);
        if (!u || !v) continue;
        // 在两棵重构树的 DFS 序平面中，变身点必须同时落在两个子树区间。
        int a = low.h.in[v], b = low.h.out[v];
        events.push_back({high.h.in[u] - 1, a, b, i, -1});
        events.push_back({high.h.out[u], a, b, i, 1});
    }
    sort(events.begin(), events.end());
    Fenwick bit(low.h.n);
    int pos = 0;
    for (auto [x, a, b, i, sign] : events) {
        while (pos < x) {
            int u = high.h.rev[++pos];
            if (u <= n) bit.add(low.h.in[u], 1);
        }
        ans[i] += sign * bit.sum(a, b);
    }
    for (int i = 1; i <= q; ++i) cout << (ans[i] > 0) << '\n';
}
