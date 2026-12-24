#ifndef ACM_GRAPH_WEIGHTED_ARC
#define ACM_GRAPH_WEIGHTED_ARC
inline constexpr int graph_inf = LLONG_MAX;
struct WeightedArc {
    int to, weight, id = 0;
};
using WeightedGraph = vector<vector<WeightedArc>>;
#endif

#ifndef ACM_GRAPH_DISTANCES
#define ACM_GRAPH_DISTANCES
inline vector<int> distances(const WeightedGraph& g, int s) {
    vector<int> d(g.size(), graph_inf);
    if (g.size() <= 1) return d;
    d[s] = 0;
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> q;
    q.emplace(0, s);
    while (!q.empty()) {
        auto [x, u] = q.top();
        q.pop();
        if (x != d[u]) continue;
        for (auto [v, w, id] : g[u])
            if (w < d[v] - x) q.emplace(d[v] = x + w, v);
    }
    return d;
}
#endif
