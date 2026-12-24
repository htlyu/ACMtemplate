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
