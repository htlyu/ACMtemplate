void run(int mode) {
    int n = mode == 1 ? 950 : 550;
    int k = mode == 0 ? n / 2 : mode == 1 ? n - 2 : n - 1;
    WeightedGraph g(n + 1);
    for (int i = 1; i < n; ++i) {
        int w = 1 + rng() % 1024;
        g[i].push_back({i + 1, w, i});
    }
    watch.start();
    auto ans = free_edge_paths(g, 1, k);
    watch.stop();
    consume(ans);
}
