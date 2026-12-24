void run(int mode) {
    int n = mode == 0 ? 120000 : 180000;
    vector<array<int, 3>> edges;
    for (int v = 2; v <= n; ++v) {
        int u = mode == 2 ? 1 + (int)(rng() % (v - 1)) : mode == 1 ? v - 1 : v / 2;
        int w = mode == 2 ? (int)rng() : mode == 1 ? LLONG_MAX : 0;
        edges.push_back({u, v, w});
    }
    auto g = weighted_graph(n, edges, true);
    int limit = mode == 1 ? LLONG_MAX : mode == 0 ? 0 : LLONG_MIN;
    watch.start();
    auto a = centroid_pairs(g, limit);
    watch.stop();
    consume(a);
}
