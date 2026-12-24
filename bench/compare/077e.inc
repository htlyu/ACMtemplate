void run(int mode) {
    int n = mode == 0   ? 12001
            : mode == 1 ? 24001
                        : 6000,
        m = mode == 0   ? 6000
            : mode == 1 ? 2500
                        : n - 1;
    vector<array<int, 3>> edges;
    if (mode == 2) {
        for (int i = n - 1; i >= 1; --i) edges.push_back({i, i + 1, -1});
    } else {
        edges = {{1, 2, -1}, {2, 3, 0}, {3, 1, 0}};
        for (int i = 4; i <= m; i++) edges.push_back({i, i + 1, 0});
    }
    watch.start();
    consume(bellman_ford(n, edges, mode ? 0 : 1));
    watch.stop();
}
