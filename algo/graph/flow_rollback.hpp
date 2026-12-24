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

#ifndef ACM_GRAPH_FLOW_ROLLBACK
#define ACM_GRAPH_FLOW_ROLLBACK
inline int remove_flow_edge(Dinic& f, int s, int t, int id) {
    auto [u, v, c, x] = f.edge(id);
    f.disable(id);
    if (u == s && v == t) return x;
    // 返回还欠的量。rev 沿反向残量搜索，实际从 b 送到 a。
    auto send = [&](int a, int b, int d, bool rev = false) {
        if (a == b || !d) return 0LL;
        bool refund = b == (rev ? t : s);
        int work = f.arc.size(), p = a, i = f.head[p], j = 0;
        f.head[p] = -i;
        for (;;) {
            if (i && d && work) {
                --work;
                int q = f.arc[i].to;
                auto& r = f.arc[i ^ rev].cap;
                if (r && f.head[q] > 0 &&
                    (refund ? (i ^ rev) & 1 : (q == b || (q != s && q != t)))) {
                    int z = min(d, r);
                    f.arc[i ^ !rev].cap += z;
                    // 预支 z，原容量减请求量的正负部分分别记下两侧余量。
                    r -= d;
                    f.arc[i].to = j; // 占用点的表头为负，借终点串起入弧。
                    j = i, i = f.head[p = q];
                    f.head[p] = -i;
                    d = p == b ? 0 : z;
                    continue;
                }
            } else {
                f.head[p] = -f.head[p];
                if (!j) break;
                j = exchange(f.arc[i = j].to, p);
                p = f.arc[i ^ 1].to;
                auto& r = f.arc[i ^ rev].cap;
                f.arc[i ^ !rev].cap -= d;
                tie(r, d) = pair{d + max(r, 0LL), d - min(r, 0LL)};
            }
            i = f.arc[i].next;
        }
        return work ? d : d - f.max_flow(rev ? b : a, rev ? a : b, d);
    };
    // 禁止从源汇中转，再各补一边。两边至多一边能补到。
    int d = v == t ? send(v, u, x, true) : send(u, v, x), a = d, b = d;
    if (u != s && v != t) a = send(u, t, d), b = send(v, s, d, true);
    send(u, s, a);
    send(v, t, b, true);
    return min(a, b);
}
#endif
