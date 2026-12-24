// 读 n m 和 m 条有向边 (u,v,下界,上界)。求无源汇可行流。
// 输出 YES 及每条边的实际流量，或在无解时输出 NO。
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

struct BoundedFlow {
    struct Result {
        int value;
        vector<int> flow;
    };
    int n;
    vector<array<int, 4>> edges;
    explicit BoundedFlow(int n) : n(n) {}
    int add_edge(int u, int v, int lo, int hi) {
        edges.push_back({u, v, lo, hi});
        return ssize(edges);
    }
    optional<Result> circulation() const { return solve(0, 0, false, false); }
    optional<Result> max_flow(int s, int t, bool nonnegative = false) const {
        return solve(s, t, true, nonnegative);
    }
    optional<Result> min_flow(int s, int t, bool nonnegative = false) const {
        return solve(s, t, false, nonnegative);
    }

    optional<Result> solve(int s, int t, bool largest, bool nonnegative) const {
        Dinic f(n + 2);
        f.arc.reserve(2 * edges.size() + 2 * n + 6);
        vector<int> d(n + 1);
        for (auto [u, v, lo, hi] : edges) {
            if (lo < 0 || lo > hi) return nullopt;
            if (u != v && lo != hi) f.add_edge(u, v, hi - lo);
            d[u] -= lo;
            d[v] += lo;
        }
        int need = 0, value = 0;
        for (int i = 1; i <= n; ++i) {
            if (d[i] > 0) f.add_edge(n + 1, i, d[i]), need += d[i];
            if (d[i] < 0) f.add_edge(i, n + 2, -d[i]);
        }
        if (need) {
            int a = s ? f.add_edge(t, s, LLONG_MAX) : 0;
            int b = s && !nonnegative ? f.add_edge(s, t, LLONG_MAX) : 0;
            if (f.max_flow(n + 1, n + 2, need) != need) return nullopt;
            // 超级源只入不出，超级汇只出不入。仅撤掉源汇之间的辅助边。
            if (a) value += f.edge(a).flow, f.disable(a);
            if (b) value -= f.edge(b).flow, f.disable(b);
        }
        if (s)
            value += largest ? f.max_flow(s, t)
                             : -f.max_flow(t, s, nonnegative ? value : LLONG_MAX);
        vector<int> flow(edges.size() + 1);
        int j = 0;
        for (int i = 1; i <= ssize(edges); ++i) {
            auto [u, v, lo, hi] = edges[i - 1];
            flow[i] = lo + (u != v && lo != hi ? f.edge(++j).flow : 0);
        }
        return Result{value, move(flow)};
    }
};

// 主程序
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    BoundedFlow f(n);
    for (int i = 1; i <= m; ++i) {
        int u, v, lower, upper;
        cin >> u >> v >> lower >> upper;
        f.add_edge(u, v, lower, upper);
    }
    auto result = f.circulation();
    if (!result) {
        cout << "NO\n";
        return 0;
    }
    cout << "YES\n";
    for (int i = 1; i <= m; ++i) cout << result->flow[i] << '\n';
}
