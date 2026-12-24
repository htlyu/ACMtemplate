// 子树众数（CF600E）。输入 n、颜色数组（值域 1..n）及 n-1 条边。
// 输出以 1 为根时各子树出现次数最多的所有颜色编号之和。
#include <bits/stdc++.h>
using namespace std;

#define int long long
using u64 = unsigned long long;

template <bool Persistent = false> struct FrequencyForest {
    // 持久化大值域才对两端的幂次阶梯做保序变换。小值域可只留第一行的返回式。
    u64 key(int x) const {
        if (!Persistent || n <= INT32_MAX || x <= 0) return max(0LL, x);
        int m = n + (n < LLONG_MAX);
        u64 rev = -(x > m / 2), d = rev ? m - min(m, x) : x;
        u64 h = d >> 57, y = d % (1ULL << 57);
        u64 w = h ? 50 : 55, u = 3ULL << 56;
        y += min<u64>(w, bit_width(y)) << w;
        if (h) y += (1ULL << 61) + h * u;
        return y ^ rev;
    }
    struct Node {
        u64 x; // 叶存原键，分叉存右侧前缀的起点。
        int32_t a, b, c, mx;
        u64 mask() const { return a ? x ^ (x - 1) : 0; }
    };
    // 持久化池分段增长。实节点编号为正，频次一的小键可取负号直接当根。
    template <class T> using Pool = conditional_t<Persistent, deque<T>, vector<T>>;
    Pool<Node> tr{{}};
    Pool<u64> sums;
    int n, spare = 0;
    explicit FrequencyForest(int n, bool sum = true) : sums(sum), n(n) {}
    Node get(int p) const { return p < 0 ? Node{u64(-p), 0, 0, 1, 1} : tr[p]; }
    Node at(int p) const {
        auto t = get(p);
        if (!t.a) t.x = key(t.x);
        return t;
    }
    int total(int p) const { return get(p).c; }
    u64 weight(int p) const { return p < 0 ? -p : sums[p]; }
    pair<int, int> mode(int p) const {
        assert(!sums.empty());
        return {get(p).mx, weight(p)};
    }
    void drop(int p) {
        if (!Persistent && p > 0) tr[p].a = exchange(spare, p);
    }
    int put(int p, int32_t a, int32_t b, u64 x = 0, int32_t c = 0) {
        assert(c >= 0);
        if (!c && (!a || !b)) return drop(p), a + b;
        if (c == 1 && x <= INT32_MAX) return drop(p), -(int)x;
        u64 s = x;
        int32_t m = c;
        if (!x) {
            auto l = at(a), r = at(b);
            x = p ? tr[p].x : r.x & -bit_floor((u64)(r.x ^ l.x));
            c = l.c + r.c;
            m = max(l.mx, r.mx);
            if (!sums.empty())
                s = (l.mx == m ? weight(a) : 0) + (r.mx == m ? weight(b) : 0);
        }
        if (Persistent || p <= 0) p = exchange(spare, tr[spare].a);
        if (!p) {
            if (tr.size() > INT32_MAX) throw length_error("FrequencyForest");
            p = tr.size();
            tr.emplace_back();
            if (!sums.empty()) sums.emplace_back();
        }
        tr[p] = {x, a, b, c, m};
        if (!sums.empty()) sums[p] = s;
        return p;
    }
    int add(int p, int x, int d = 1) {
        assert(1 <= x && x <= n);
        return d ? merge(p, -x, d) : p;
    }
    // 第三个参数只供 add 使用，临时负键在写入儿子前才转成正式叶。
    int merge(int p, int q, int d = 1) {
        if (!q || (!p && q > 0)) return p + q;
        assert(Persistent || p < 0 || p != q);
        auto t = at(p), u = at(q);
        int c = q < 0 ? d : u.c;
        if (c > INT32_MAX - t.c) throw overflow_error("FrequencyForest");
        assert(c >= -t.c);
        if (t.mask() < u.mask()) swap(t, u), swap(p, q);
        if ((t.x ^ u.x) > t.mask()) {
            if (q < 0 && (d != 1 || q < -INT32_MAX)) q = put(0, 0, 0, -q, d);
            if (u.x < t.x) swap(p, q);
            return put(0, p, q);
        }
        if (t.mask() == u.mask()) {
            drop(q);
            if (!t.a) return put(p, 0, 0, get(p).x, t.c + c);
            t.a = merge(t.a, u.a);
            t.b = merge(t.b, u.b);
        } else if (u.x < t.x)
            t.a = merge(t.a, q, d);
        else
            t.b = merge(t.b, q, d);
        return put(p, t.a, t.b);
    }
    pair<int, int> split(int p, int l, int r) { return cut(p, key(l), key(r)); }
    pair<int, int> cut(int p, u64 l, u64 r) {
        auto t = at(p);
        u64 L = t.x & ~t.mask(), R = t.x | t.mask();
        if (R < l || r < L) return {p, 0};
        if (l <= L && R <= r) return {0, p};
        auto [a, b] = cut(t.a, l, r);
        auto [c, d] = cut(t.b, l, r);
        if (!a && !c) return {0, p};
        if (!b && !d) return {p, 0};
        return {put(p, a, c), put(0, b, d)};
    }
    int mode_key(int p, bool last = true) const {
        auto t = get(p);
        if (!t.a) return t.x;
        if (last) swap(t.a, t.b);
        return mode_key(get(t.a).mx == t.mx ? t.a : t.b, last);
    }
    array<int, 3> query(int p, int l, int r) const {
        u64 L = key(l), R = key(r);
        int c = 0, m = 0, a = 0;
        auto go = [&](auto&& self, int p) -> void {
            auto t = at(p);
            u64 d = t.mask();
            if (L <= (t.x & ~d) && (t.x | d) <= R) {
                c += t.c;
                if (t.mx > m) m = t.mx, a = p;
            } else if (t.a) {
                if (L < t.x) self(self, t.a);
                if (R >= t.x) self(self, t.b);
            }
        };
        go(go, p);
        return {c, m, mode_key(a, false)};
    }
    void for_each(int p, auto visit) const {
        const auto t = get(p);
        if (t.a)
            for_each(t.a, std::ref(visit)), for_each(t.b, std::ref(visit));
        else if (p) {
            int x = t.x;
            visit(x, t.c);
        }
    }
};

struct Hld {
    int n, root;
    vector<int> parent, depth, top, in, out, rev, heavy, size;
    explicit Hld(const vector<vector<int>>& g = {}, int start = 1)
        : n(g.empty() ? 0 : g.size() - 1), root(n ? start : 0), parent(n + 1),
          depth(n + 1), top(n + 1), in(n + 1), out(n + 1), rev(n + 1), heavy(n + 1),
          size(n + 1, 1) {
        size[0] = 0;
        if (!n) return;
        assert(1 <= root && root <= n);
        int m = 1;
        rev[1] = root;
        for (int i = 1; i <= m; ++i) {
            int u = rev[i];
            for (int v : g[u])
                if (v != parent[u]) {
                    assert(v != root && !parent[v]);
                    parent[v] = u;
                    depth[v] = depth[u] + 1;
                    rev[++m] = v;
                }
        }
        assert(m == n);
        for (int i = n; i > 1; --i) {
            int u = rev[i], p = parent[u];
            size[p] += size[u];
            if (size[u] > size[heavy[p]]) heavy[p] = u;
        }
        // 轻子树从父区间右端拿整段，最左边留给重子树。
        out[0] = n;
        for (int i = 1; i <= n; ++i) {
            int u = rev[i], p = parent[u];
            bool light = heavy[p] != u;
            if (light) out[p] -= size[u];
            top[u] = light ? u : top[p];
            in[u] = (light ? out[p] : in[p]) + 1;
            out[u] = in[u] + size[u] - 1;
        }
        for (int u = 1; u <= n; ++u) {
            rev[in[u]] = u;
            out[u] = in[u] + size[u] - 1;
        }
    }

    bool is_ancestor(int u, int v) const { return in[u] <= in[v] && in[v] <= out[u]; }
    int kth_ancestor(int u, int k) const {
        if (k < 0 || k > depth[u]) return 0;
        int d = depth[u] - k;
        while (depth[top[u]] > d) u = parent[top[u]];
        return rev[in[u] - depth[u] + d];
    }
    int highest_ancestor(int u, auto ok) const {
        if (!ok(u)) return 0;
        while (parent[top[u]] && ok(parent[top[u]])) u = parent[top[u]];
        return *partition_point(rev.begin() + in[top[u]], rev.begin() + in[u],
                                [&](int x) { return !ok(x); });
    }
    int path(int u, int v, auto f, bool edges = false) const {
        while (true) {
            if (in[u] > in[v]) swap(u, v);
            if (top[u] == top[v]) break;
            f(in[top[v]], in[v]);
            v = parent[top[v]];
        }
        if (in[u] + edges <= in[v]) f(in[u] + edges, in[v]);
        return u;
    }
    int lca(int u, int v) const {
        return path(u, v, [](int, int) {});
    }
};

// 主程序
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> color(n + 1), root(n + 1), ans(n + 1);
    for (int i = 1; i <= n; ++i) cin >> color[i];
    vector<vector<int>> g(n + 1);
    for (int i = 1; i < n; ++i) {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    Hld h(g);
    FrequencyForest<> f(n);
    for (int i = n; i >= 1; --i) {
        int u = h.rev[i], p = h.parent[u];
        root[u] = f.add(root[u], color[u]);
        ans[u] = f.mode(root[u]).second;
        if (p) root[p] = f.merge(root[p], root[u]);
    }
    for (int i = 1; i <= n; ++i) cout << ans[i] << (i == n ? '\n' : ' ');
}
