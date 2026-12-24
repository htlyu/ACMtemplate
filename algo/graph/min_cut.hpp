#ifndef ACM_GRAPH_DINIC
#define ACM_GRAPH_DINIC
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
#endif

#ifndef ACM_GRAPH_SCC_IDS
#define ACM_GRAPH_SCC_IDS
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
#endif

#ifndef ACM_GRAPH_CUT_COMPONENTS
#define ACM_GRAPH_CUT_COMPONENTS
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
#endif

#ifndef ACM_GRAPH_MIN_CUT
#define ACM_GRAPH_MIN_CUT
struct CutEdge {
    bool possible, required;
};

inline vector<CutEdge> cut_edges(const Dinic& f, int s, int t) {
    auto [k, c] = cut_components(f, s, t);
    vector<CutEdge> ans(f.edge_count() + 1);
    vector<int> ask, src(k + 1), dst(k + 1);
    int n = 0, m = 0;
    for (int i = 1; i <= f.edge_count(); ++i) {
        auto [x, y, w, z] = f.edge(i);
        int u = c[x], v = c[y];
        if (u < v)
            ans[i] = {true, u == 1 && v == k};
        else if (!w && 1 < v && v < u && u < k) {
            if (!src[u]) src[u] = ++n;
            if (!dst[v]) dst[v] = ++m;
            ask.push_back(i);
        }
    }
    if (!n) return ans;
    bool back = n > m;
    if (back) swap(src, dst), swap(n, m);
    vector<int32_t> h(f.n + 1);
    fill(dst.begin(), dst.end(), 0);
    for (int i = 1; i <= f.n; ++i) h[i] = exchange(dst[c[i]], i);
    for (int base = 1; base <= n; base += 64) {
        vector<u64> mask(k + 1);
        for (int j = 2; j < k; ++j) {
            int a = back ? j : k + 1 - j, d = src[a] - base;
            if (0 <= d && d < 64) mask[a] |= 1ULL << d;
            if (mask[a])
                for (int u = dst[a]; u; u = h[u])
                    for (int i = f.head[u]; i; i = f.arc[i].next)
                        if (f.arc[i ^ back].cap) mask[c[f.arc[i].to]] |= mask[a];
        }
        for (int i : ask) {
            auto [x, y, w, z] = f.edge(i);
            if (back) swap(x, y);
            int d = src[c[x]] - base;
            if (0 <= d && d < 64) ans[i].possible = !(mask[c[y]] >> d & 1);
        }
    }
    return ans;
}
#endif
