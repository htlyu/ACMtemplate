#ifndef ACM_GRAPH_WEIGHTED_ARC
#define ACM_GRAPH_WEIGHTED_ARC
inline constexpr int graph_inf = LLONG_MAX;
struct WeightedArc {
    int to, weight, id = 0;
};
using WeightedGraph = vector<vector<WeightedArc>>;
#endif

#ifndef ACM_GRAPH_WEIGHTED_GRAPH
#define ACM_GRAPH_WEIGHTED_GRAPH
// 无向边两条弧共用输入编号。
inline WeightedGraph weighted_graph(int n, const vector<array<int, 3>>& edges,
                                    bool undirected = false) {
    WeightedGraph g(n + 1);
    vector<int> deg(n + 1);
    for (auto [u, v, w] : edges) {
        ++deg[u];
        if (undirected) ++deg[v];
    }
    for (int u = 1; u <= n; ++u) g[u].reserve(deg[u]);
    int id = 0;
    for (auto [u, v, w] : edges) {
        g[u].emplace_back(v, w, ++id);
        if (undirected) g[v].emplace_back(u, w, id);
    }
    return g;
}
#endif
