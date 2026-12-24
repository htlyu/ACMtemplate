#ifndef ACM_GRAPH_WEIGHTED_ARC
#define ACM_GRAPH_WEIGHTED_ARC
inline constexpr int graph_inf = LLONG_MAX;
struct WeightedArc {
    int to, weight, id = 0;
};
using WeightedGraph = vector<vector<WeightedArc>>;
#endif
