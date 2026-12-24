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

#ifndef ACM_GRAPH_VERTEX_CUT
#define ACM_GRAPH_VERTEX_CUT
inline optional<pair<int, vector<int>>> vertex_cut(const vector<int>& cost,
                                                   const vector<array<int, 2>>& edges,
                                                   int s, int t,
                                                   bool allow_ends = false) {
    if (cost[s] > cost[t]) swap(s, t);
    int n = ssize(cost) - 1;
    vector<int> in(n + 1), out(n + 1);
    iota(in.begin(), in.end(), 0LL);
    iota(out.begin(), out.end(), n);
    out[s] = s;
    out[t] = t;
    // 只保留最后一次进入源邻居、第一次进入汇邻居的片段。
    for (auto [u, v] : edges) {
        if (u == t || v == s) swap(u, v);
        if (u == s) in[v] = s;
        if (v == t) out[u] = t;
    }
    if (in[t] == s) return allow_ends ? optional(pair{cost[s], vector<int>{s}}) : nullopt;
    Dinic f(2 * n);
    for (int i = 1; i <= n; ++i)
        if (i != s && i != t) f.add_edge(in[i], out[i], cost[i]);
    for (auto [u, v] : edges)
        if (u != v) {
            if (out[u] != t && in[v] != s) f.add_edge(out[u], in[v], LLONG_MAX);
            if (out[v] != t && in[u] != s) f.add_edge(out[v], in[u], LLONG_MAX);
        }
    int z = f.max_flow(s, t, allow_ends ? cost[s] : LLONG_MAX);
    if (allow_ends && z == cost[s]) return pair{z, vector<int>{s}};
    // 饱和转移弧的尾点只能经该弧的逆弧抵达，故转移弧不跨源割。
    auto side = f.min_cut(s);
    if (side[t]) throw overflow_error("vertex_cut");
    vector<int> chosen;
    for (int i = 1; i <= n; ++i)
        if (side[in[i]] && !side[out[i]]) chosen.push_back(i);
    return pair{z, move(chosen)};
}
#endif
