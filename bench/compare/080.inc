void run(int mode) {
    int n = mode == 1 ? 10000 : mode == 2 ? 16000 : 5000;
    int m = mode == 1 ? 50000 : mode == 2 ? 15999 : 20000;
    int k = mode == 1 ? 10 : mode == 2 ? 25 : 5;
    WeightedGraph g(n + 1);
    for (int i = 1; i <= m; ++i) {
        int u = i < n ? i : rng() % n + 1;
        int v = i < n ? i + 1 : rng() % n + 1;
        int w = mode == 2 ? i % 3 + 1 : rng() % 1001;
        g[u].push_back({v, w, i});
        g[v].push_back({u, w, i});
    }
    watch.start();
    auto ans = free_edge_paths(g, 1, k);
    watch.stop();
    consume(ans);
}
