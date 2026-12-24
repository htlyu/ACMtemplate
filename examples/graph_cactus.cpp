// 读 n m q、m 条无向非负权仙人掌边和 q 对点。每行输出最短距离，不可达输出 -1。
#include <bits/stdc++.h>
using namespace std;

#define int long long
using i128 = __int128_t;

struct LcaRmq {
    vector<unsigned> in, label, mask, up;
    static unsigned low(unsigned x) { return x & -x; }

    explicit LcaRmq(const vector<vector<int>>& g = {}, int root = 1) {
        int n = ssize(g) - 1;
        if (n <= 0) return;
        assert(1 <= root && root <= n);
        if (n > INT32_MAX) throw length_error("LcaRmq");
        in.resize(n + 1);
        mask.resize(n + 1);
        up.resize(n + 1);
        // 左边存 DFS 序，右边作栈，mask 暂存父亲。
        up[n] = root;
        for (int i = 1, k = n; i <= n; ++i) {
            int u = up[k++];
            up[i] = u;
            in[u] = i;
            for (int v : g[u])
                if (v != mask[u]) {
                    mask[v] = u;
                    up[--k] = v;
                }
        }
        build();
    }
    explicit LcaRmq(const auto& h)
        : in(h.in.begin(), h.in.end()), mask(h.parent.begin(), h.parent.end()),
          up(h.rev.begin(), h.rev.end()) {
        if (h.n > INT32_MAX) throw length_error("LcaRmq");
        build();
    }
    void build() {
        label = in;
        for (int u : views::reverse(up)) {
            int p = mask[u];
            if (p && low(label[p]) < low(label[u])) label[p] = label[u];
        }
        // 逆序号表改存所在同标链的链顶之父。
        for (auto& x : up) {
            int u = x, p = mask[u];
            mask[u] = mask[p] | low(label[u]);
            x = label[u] == label[p] ? up[in[p]] : p;
        }
    }
    int lca(int u, int v) const {
        unsigned d = bit_floor((label[u] ^ label[v]) | 1u);
        unsigned h = low(mask[u] & mask[v] & -d);
        auto lift = [&](unsigned x) {
            unsigned k = bit_floor(mask[x] & (h - 1));
            return k ? up[(label[x] & -k) | k] : x;
        };
        u = lift(u);
        v = lift(v);
        return in[u] < in[v] ? u : v;
    }
};

struct Cactus {
    LcaRmq f;
    // d 为根距，t 区分两个半环。z 是环尾，c 正指下一点，负指沿桥回到的入口。
    struct Point {
        i128 d : 96, z : 32, t : 96, c : 32;
    };
    vector<Point> h;
    Cactus(int n, const vector<array<int, 3>>& edges) {
        if (n >= INT32_MAX) throw length_error("Cactus");
        h.resize(n + 2);
        vector<int> head(n + 1), next(2 * edges.size() + 2);
        for (int i = 2; i < ssize(next); i++)
            next[i] = exchange(head[edges[i / 2 - 1][i & 1]], i);
        auto& p = f.mask;
        p.resize(n + 2);
        f.in.resize(n + 2);
        f.up = {0, (unsigned)n + 1};
        f.up.reserve(n + 2);
        for (int s = 1; s <= n; ++s) {
            if (p[s]) continue;
            p[s] = n + 1;
            f.up.push_back(s);
            for (int u = s; u != n + 1;) {
                int i = head[u];
                if (!i) {
                    u = p[u];
                    continue;
                }
                head[u] = exchange(next[i], -1);
                if (next[i ^ 1] < 0) continue;
                auto [a, b, w] = edges[i / 2 - 1];
                int v = a ^ b ^ u;
                if (!p[v]) {
                    p[v] = u;
                    h[v].t = h[u].t + w;
                    h[v].d = w;
                    f.up.push_back(u = v);
                    continue;
                }
                // 向上标记每条入环的父边，环顶仍留给上一层。
                i128 len = h[u].t - h[v].t + w;
                for (int x = u, y = v; x != v; y = x, x = p[x]) {
                    if (h[x].z) throw invalid_argument("not a cactus");
                    i128 d = h[x].t - h[v].t, t = min(d, len - d);
                    h[x] = {t, u, d > t ? len : 0, y};
                }
            }
        }
        // 先序累加。环尾的下一点是环顶，根距 D，两侧标记 2D 和 2D+环长。
        for (int i = 1; i <= n + 1; ++i) {
            int x = f.up[i], z = h[x].z, v = z ? h[z].c : p[x];
            f.in[x] = i;
            h[x].d += h[v].d;
            if (z)
                h[x].t += 2 * h[v].d;
            else
                h[x].z = h[v].z, h[x].c = -at(v);
        }
        f.build();
    }
    int at(int u) const { return h[u].c > 0 ? u : -h[u].c; }
    i128 distance(int u, int v) const {
        i128 s = h[u].d + h[v].d;
        int x = at(u), y = at(v);
        if (h[u].z != h[v].z || x == y) {
            x = f.lca(u, v);
            if (x == ssize(h) - 1) return -1;
            int z = h[x].z, c = h[x].c;
            if (c <= 0 || x == z) return s - 2 * h[x].d;
            if (f.in[u] > f.in[v]) swap(u, v);
            // 至多一端在续环儿子 c 的子树中，取先序首个不早于 c 的端点。
            int p = f.in[u] >= f.in[c] ? u : v;
            y = f.lca(p, z);
        }
        i128 d = h[x].d, e = h[y].d, a = h[x].t, b = h[y].t;
        return s - (a == b ? 2 * min(d, e) : max(min(a, b), 2 * (d + e) - max(a, b)));
    }
};

inline string to_decimal(i128 x) {
    char s[40], *p = s + 40;
    constexpr int b = 1'000'000'000'000'000'000LL;
    // 每份余数加上 b 得 19 位。只留下后 18 位，最高的 1 由下一份覆盖。
    while (x != int64_t(x)) {
        to_chars(p - 19, p, b + abs(int64_t(x % b)));
        p -= 18, x /= b;
    }
    char a[20];
    return {copy_backward(a, to_chars(a, a + 20, int64_t(x)).ptr, p), s + 40};
}

// 主程序
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, q;
    cin >> n >> m >> q;
    vector<array<int, 3>> edges(m);
    for (auto& [u, v, w] : edges) cin >> u >> v >> w;
    Cactus cactus(n, edges);
    while (q--) {
        int u, v;
        cin >> u >> v;
        cout << to_decimal(cactus.distance(u, v)) << '\n';
    }
}
