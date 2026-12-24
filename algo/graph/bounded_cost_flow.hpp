#ifndef ACM_GRAPH_INTEGER_COST_FLOW
#define ACM_GRAPH_INTEGER_COST_FLOW
struct FlowPrice;
template <class Cost = int> struct MinCostFlow {
    static constexpr bool real = is_floating_point_v<Cost>;
    using Sum = conditional_t<real, long double, i128>;
    using Price = conditional_t<real, FlowPrice, i128>;
    struct Arc {
        int to, cap;
    };
    vector<Sum> cost{0};
    int n;
    Sum eps;
    u128 cap = 1;
    vector<vector<int>> g;
    vector<Arc> arc{{}, {}};
    explicit MinCostFlow(int n, Sum eps = 0) : n(n), eps(eps), g(n + 1) {}
    int add_edge(int u, int v, int c, Sum w) {
        int i = ssize(arc);
        g[u].push_back(i);
        g[v].push_back(i + 1);
        if constexpr (real)
            if (w) cost[0] = max(cost[0], abs(w)), cap += c;
        cost.push_back(w);
        arc.push_back({v, c});
        arc.push_back({u, 0});
        return i / 2;
    }
    int flow(int id) const { return arc[2 * id + 1].cap; }
    optional<pair<int, Sum>> send(int s, int t, int limit = LLONG_MAX) {
        if (s == t || limit <= 0) return pair<int, Sum>{};
        if constexpr (real) return Price::send(*this, s, t, limit);
        return solve(s, t, limit, eps, cost);
    }
    template <class C>
    optional<pair<int, C>> solve(int s, int t, int limit, C eps, const vector<C>& price) {
        constexpr bool exact = is_floating_point_v<C>;
        using Label = conditional_t<exact, FlowPrice, i128>;
        int total = 0;
        Label spent{}, last{};
        if constexpr (!exact) last = price[0];
        vector<Label> d(n + 1);
        vector<int> p(n + 1);
        queue<int> q;
        // 正反弧共用原价。逆向在距离上直接做减法，避免取反 i128 最小值。
        auto relax = [&](int u, int i, bool tight) -> int {
            auto [v, cap] = arc[i];
            if (!cap) return 0;
            C w = price[i / 2];
            if constexpr (exact)
                return d[v].relax(d[u], i & 1 ? -w : w, eps, p[v], tight);
            else {
                i128 z;
                if (i & 1 ? __builtin_sub_overflow(d[u], w, &z)
                          : __builtin_add_overflow(d[u], w, &z))
                    return d[u] < 0 ? -1 : 0;
                if (tight) return z == d[v];
                if (p[v] && (z >= d[v] || u128(d[v]) - z <= u128(eps))) return 0;
                d[v] = z;
                return 1;
            }
        };
        while (total < limit) {
            fill(p.begin(), p.end(), 0);
            d[s] = {};
            p[s] = -1;
            q.push(s);
            // p 的负号表示在队中。无可达负环时，第 n 轮不应再有改善。
            for (int r = n; !q.empty(); --r) {
                if (!r) return nullopt;
                for (int k = ssize(q); k; --k) {
                    int u = q.front();
                    q.pop();
                    p[u] = -p[u];
                    for (int i : g[u]) {
                        int v = arc[i].to, ok = relax(u, i, false);
                        if (!ok) continue;
                        if (ok < 0 || u == v) return nullopt;
                        if (p[v] >= 0) q.push(v);
                        p[v] = -i;
                    }
                }
            }
            if (!p[t]) break;
            // 先沿前驱送一条。同价时试送紧路，复用 p 的负号标记当前栈。
            vector<int> cur;
            int before = total, u = t;
            while (u) {
                if (u == t) {
                    int x = limit - total;
                    for (int v = t; v != s; v = arc[p[v] ^ 1].to)
                        x = min(x, arc[p[v] = abs(p[v])].cap);
                    for (int v = t; v != s; v = arc[p[v] ^ 1].to)
                        arc[p[v]].cap -= x, arc[p[v] ^ 1].cap += x;
                    if ((total += x) == limit || last != d[t]) break;
                    cur.resize(n + 1);
                    p[u = s] = -1;
                } else if (cur[u] == ssize(g[u])) {
                    // 退到源点时，标记 −1 经反弧 0 回到哨兵点。
                    u = arc[(-exchange(p[u], 0)) ^ 1].to;
                } else {
                    int i = g[u][cur[u]], v = arc[i].to;
                    if (p[v] > 0 && relax(u, i, true) > 0)
                        p[v] = -i, u = v;
                    else
                        ++cur[u];
                }
            }
            last = d[t];
            if constexpr (exact)
                last.charge(spent, total - before);
            else
                spent = u128(spent) + u128(total - before) * last;
        }
        return pair{total, C(spent)};
    }
};
#endif

#ifndef ACM_GRAPH_BOUNDED_COST_FLOW
#define ACM_GRAPH_BOUNDED_COST_FLOW
inline optional<pair<i128, vector<int>>>
bounded_cost_flow(int n, const vector<array<int, 5>>& edges, int s = 0, int t = 0,
                  int demand = 0) {
    if (demand && (s == t || s < 1 || s > n || t < 1 || t > n || demand == LLONG_MIN))
        return nullopt;
    int source = n + 1, sink = n + 2, need = 0;
    vector<int> b(n + 1), ans(1);
    ans.reserve(edges.size() + 1);
    if (demand) b[s] = demand, b[t] = -demand;
    i128 cost = 0;
    for (auto [u, v, lo, hi, w] : edges) {
        if (lo < 0 || lo > hi) return nullopt;
        // 先逐边取最便宜的流量，只需用非负费用改变初值。
        int x = w < 0 ? hi : lo;
        ans.push_back(x);
        cost += i128(x) * w;
        b[u] -= x;
        b[v] += x;
    }
    if (ranges::none_of(b, [](int x) { return x != 0; })) return pair{cost, move(ans)};
    MinCostFlow<> f(sink);
    f.cost.reserve(edges.size() + n + 1);
    f.arc.reserve(2 * (edges.size() + n + 1));
    for (auto [u, v, lo, hi, w] : edges) {
        if (u == v || lo == hi) continue;
        if (w < 0)
            f.add_edge(v, u, hi - lo, -i128(w));
        else
            f.add_edge(u, v, hi - lo, w);
    }
    for (int i = 1; i <= n; ++i)
        if (b[i] > 0) {
            f.add_edge(source, i, b[i], 0);
            need += b[i];
        } else if (b[i] < 0)
            f.add_edge(i, sink, -b[i], 0);
    auto a = f.send(source, sink, need);
    if (!a || a->first < need) return nullopt;
    for (int i = 1, j = 0; i <= ssize(edges); ++i) {
        auto [u, v, lo, hi, w] = edges[i - 1];
        if (u != v && lo < hi) ans[i] += (w < 0 ? -1 : 1) * f.flow(++j);
    }
    return pair{cost + a->second, move(ans)};
}
#endif
