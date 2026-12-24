// SDOI2014 LIS。读 T，多测每组给 n 及三列序列 a、正删除代价 b、优先级 c。
// 求使严格 LIS 长度下降的最小代价，等价时优先删除 c 较小的项。
// 输出代价、删除数量和升序下标。要求各组代价总和小于 LLONG_MAX。
#include <bits/stdc++.h>
using namespace std;

#define int long long

struct Dinic {
    struct Arc {
        int32_t to, next;
        int cap;
    };
    struct Edge {
        int from, to, capacity, flow;
    };
    int n;
    vector<int32_t> head;
    vector<Arc> arc{{}, {}};
    explicit Dinic(int n) : n(n) {
        if (n > INT32_MAX) throw length_error("Dinic");
        head.resize(n + 1);
    }
    int edge_count() const { return ssize(arc) / 2 - 1; }
    int add_edge(int u, int v, int cap) {
        if (ssize(arc) >= INT32_MAX) throw length_error("Dinic");
        arc.push_back({(int32_t)v, exchange(head[u], ssize(arc)), cap});
        arc.push_back({(int32_t)u, exchange(head[v], ssize(arc)), 0});
        return edge_count();
    }
    Edge edge(int id) const {
        auto a = arc[2 * id], b = arc[2 * id + 1];
        return {b.to, a.to, a.cap + b.cap, b.cap};
    }
    // 只清残量，删带流边须另行恢复守恒。
    void disable(int id) { arc[2 * id].cap = arc[2 * id + 1].cap = 0; }

    template <class T = int32_t> vector<T> bfs(int s, bool backward, int stop = 0) const {
        vector<T> d(n + 1);
        vector<int32_t> q{(int32_t)s};
        d[s] = 1;
        for (int j = 0; j < ssize(q); ++j) {
            int u = q[j];
            for (int i = head[u]; i; i = arc[i].next) {
                int v = arc[i].to;
                if (d[v] || !arc[i ^ backward].cap) continue;
                d[v] = stop ? d[u] + 1 : 1;
                if (v == stop) return d;
                q.push_back(v);
            }
        }
        return d;
    }
    vector<char> min_cut(int s, bool backward = false) const {
        return bfs<char>(s, backward);
    }

    // 层次 DAG 上前送预流。出弧用尽即冻结，沿本轮入弧退还余量。
    int max_flow(int s, int t, int limit = LLONG_MAX) {
        if (s == t || limit <= 0) return 0;
        vector<int> x(n + 1);
        x[s] = limit;
        while (x[s]) {
            auto d = bfs(t, true, s);
            if (!d[s]) break;
            auto cur = head;
            vector<int> sent(edge_count() + 1);
            deque<int32_t> q{(int32_t)s};
            while (!q.empty()) {
                int u = q.front();
                q.pop_front();
                while (x[u] && cur[u]) {
                    bool back = cur[u] < 0;
                    int i = abs(cur[u]), v = arc[i].to;
                    int f = back ? (d[v] == d[u] + 1 ? sent[i / 2] : 0)
                                 : (d[v] == d[u] - 1 && cur[v] > 0 ? arc[i].cap : 0);
                    if (f) {
                        f = min(f, x[u]);
                        if (!x[v] && v != t) q.push_back(v);
                        x[u] -= f;
                        x[v] += f;
                        arc[i].cap -= f;
                        arc[i ^ 1].cap += f;
                        sent[i / 2] += back ? -f : f;
                        if (!x[u]) break;
                    }
                    cur[u] = back ? -arc[i].next : arc[i].next;
                    if (!cur[u] && u != s) cur[u] = -head[u];
                }
            }
        }
        return x[t];
    }
};

// 0 未访问，负数为活跃点的 low，正数为逆拓扑分量号。
template <signed_integral T = int> auto scc_ids(int n, auto next) {
    assert(n <= numeric_limits<T>::max());
    vector<T> p(n + 1), id(n + 1);
    int t = -n, cnt = 0, top = 0;
    for (int s = 1; s <= n; ++s) {
        for (int u = 0, v = s;; v = next(u)) {
            if (!v) {
                v = u;
                // 回溯时 p 的负号标记非根，随后复用为栈链接。
                u = abs(p[v]);
                if (p[v] < 0)
                    p[v] = exchange(top, v);
                else {
                    ++cnt;
                    while (top && id[top] >= id[v]) {
                        id[top] = cnt;
                        top = p[top];
                    }
                    id[v] = cnt;
                }
            }
            if (!id[v]) {
                p[v] = u;
                u = v;
                id[u] = t++;
            } else if (id[v] < id[u]) {
                p[u] = -abs(p[u]);
                id[u] = id[v];
            }
            if (!u) break;
        }
    }
    return pair{cnt, move(id)};
}

// 最大流后，编号 1、k 依次是所有最小割的强制源侧、强制汇侧。
inline auto cut_components(const Dinic& f, int s, int t) {
    auto h = f.head;
    int all = f.n;
    return scc_ids<int32_t>(f.n, [&](int u) -> int {
        if (u == t && all) return all--;
        auto& i = h[u];
        while (i > 0) {
            auto a = f.arc[i];
            i = a.next;
            if (a.cap) return a.to;
        }
        return exchange(i, -1) ? 0 : s;
    });
}

// 主程序
void solve() {
    int n;
    cin >> n;
    vector<int> a(n + 1), b(n + 1), c(n + 1);
    for (int i = 1; i <= n; ++i) cin >> a[i];
    for (int i = 1; i <= n; ++i) cin >> b[i];
    for (int i = 1; i <= n; ++i) cin >> c[i];
    int inf = accumulate(b.begin(), b.end(), 1LL);

    int s = 2 * n + 1, t = s + 1;
    Dinic f(t + 2 * n);
    vector<vector<int>> layer;
    for (int i = 1; i <= n; ++i) {
        int k = ranges::lower_bound(layer, a[i], {},
                                    [&](const auto& row) { return a[row.back()]; }) -
                layer.begin();
        if (k == ssize(layer)) layer.emplace_back();
        layer[k].push_back(i);
        f.add_edge(i, i + n, b[i]);
        if (!k) f.add_edge(s, i, inf);
    }
    if (n)
        for (int i : layer.back()) f.add_edge(i + n, t, inf);

    // 相邻两层的前驱是窗口。按首窗右端切组，左半倒扫、右半顺扫，窗口每次只增。
    int tot = t;
    for (int k = 1; k < ssize(layer); ++k) {
        auto &p = layer[k - 1], &q = layer[k];
        int r = 0;
        for (int l = 0, h; l < ssize(q); l = h) {
            while (r < ssize(p) && p[r] < q[l]) ++r;
            h = l + 1;
            while (h < ssize(q) && a[p[r - 1]] < a[q[h]]) ++h;
            for (int d : {-1, 1}) {
                int x = r, top = 0;
                for (int j = d < 0 ? h - 1 : l; l <= j && j < h; j += d) {
                    int y = x;
                    if (d < 0)
                        while (y && a[p[y - 1]] < a[q[j]]) --y;
                    else
                        while (y < ssize(p) && p[y] < q[j]) ++y;
                    if (x != y) {
                        if (top) f.add_edge(top, tot + 1, inf);
                        top = ++tot;
                        for (int i = min(x, y); i < max(x, y); ++i)
                            f.add_edge(p[i] + n, top, inf);
                        x = y;
                    }
                    if (top) f.add_edge(top, q[j], inf);
                }
            }
        }
    }

    int best = f.max_flow(s, t);
    auto [k, id] = cut_components(f, s, t);
    // 固定新端点。源侧沿正残量向前，汇侧沿正残量反向扩张。
    vector<int> q;
    auto fix = [&](int x, int side) {
        if (id[x] == side) return;
        id[x] = side;
        q = {x};
        for (int j = 0; j < ssize(q); ++j) {
            int u = q[j];
            for (int i = f.head[u]; i; i = f.arc[i].next) {
                int v = f.arc[i].to;
                if (id[v] != side && f.arc[i ^ (side == k)].cap)
                    id[v] = side, q.push_back(v);
            }
        }
    };
    vector<int> order(n);
    iota(order.begin(), order.end(), 1LL);
    sort(order.begin(), order.end(),
         [&](int i, int j) { return tie(c[i], i) < tie(c[j], j); });
    // 正容量弧至少有一侧残量，只有编号严格递增才可放进割。
    int count = 0;
    for (int i : order)
        if (id[i] < id[i + n]) fix(i, 1), fix(i + n, k), ++count;
    cout << best << ' ' << count << '\n';
    for (int i = 1; i <= n; ++i)
        if (id[i] == 1 && id[i + n] == k) cout << i << ' ';
    cout << '\n';
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int tests;
    cin >> tests;
    while (tests--) solve();
}
