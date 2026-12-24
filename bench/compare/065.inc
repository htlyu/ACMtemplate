void run(int mode) {
    int n = mode == 0 ? 70000 : mode == 1 ? 200000 : 250000;
    vector<array<int, 3>> edges;
    for (int i = 2; i <= n; ++i) {
        int p = mode == 0 ? 1 + rng() % (i - 1) : mode == 1 ? i - 1 : 1;
        int w = mode == 0   ? (int)(rng() % 201) - 100
                : mode == 1 ? (int)(rng() % 2000000000001LL) - 1000000000000LL
                : i % 2     ? LLONG_MIN
                            : LLONG_MAX;
        edges.push_back({p, i, w});
    }
    auto g = weighted_graph(n, edges, true);
    int limit = mode == 0 ? 15 : mode == 1 ? 0 : -1;
    watch.start();
    auto a = centroid_pairs(g, limit);
    watch.stop();
    consume(a);
}
