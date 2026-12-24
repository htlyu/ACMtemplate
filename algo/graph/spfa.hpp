#ifndef ACM_GRAPH_WEIGHTED_ARC
#define ACM_GRAPH_WEIGHTED_ARC
inline constexpr int graph_inf = LLONG_MAX;
struct WeightedArc {
    int to, weight, id = 0;
};
using WeightedGraph = vector<vector<WeightedArc>>;
#endif

#ifndef ACM_GRAPH_CHECKED_DISTANCES
#define ACM_GRAPH_CHECKED_DISTANCES
constexpr i128 path_inf = i128(1) << 126;
vector<int> checked_distances(const vector<i128>& d) {
    vector<int> a(d.size(), LLONG_MAX);
    for (int i = 1; i < ssize(d); ++i)
        if (d[i] != path_inf) {
            if (d[i] < LLONG_MIN || d[i] >= LLONG_MAX) throw overflow_error("distance");
            a[i] = d[i];
        }
    return a;
}
#endif

#ifndef ACM_GRAPH_SPFA
#define ACM_GRAPH_SPFA
optional<vector<int>> spfa(const WeightedGraph& g, int s) {
    int n = ssize(g) - 1;
    vector<i128> d(g.size(), s ? path_inf : 0);
    int touched = 0;
    if (s) d[s] = 0;
    vector<int> p(g.size());
    queue<int> q;
    for (int i = s ? s : 1; i <= (s ? s : n); i++) q.push(p[i] = i);
    for (int pass = 0; !q.empty(); ++pass) {
        if (pass > touched) return nullopt;
        for (int k = q.size(); k; --k) {
            int u = q.front();
            q.pop();
            // p 同时表示在队与最近改善者。父亲已重新入队，旧值一定会再降。
            int a = exchange(p[u], 0);
            if (p[a]) continue;
            for (auto [v, w, id] : g[u])
                if (d[u] + w < d[v]) {
                    touched += d[v] == (s ? path_inf : 0);
                    d[v] = d[u] + w;
                    if (v == u || v == a || d[v] < -path_inf) return nullopt;
                    if (!p[v]) q.push(v);
                    p[v] = u;
                }
        }
    }
    return checked_distances(d);
}
#endif
