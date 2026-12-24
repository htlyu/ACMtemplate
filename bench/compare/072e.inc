void run(int mode) {
    int n = mode == 0 ? 120000 : mode == 1 ? 350000 : 60000;
    vector<vector<int>> g(n + 1);
    for (int u = 1; u <= n / 2; ++u) {
        int m = mode == 2 ? 64 : 10;
        for (int j = 0; j < m; ++j)
            g[u].push_back(mode == 2 ? n - j : rng() % (n / 2) + n / 2 + 1);
    }
    watch.start();
    auto result = topological_sort(g, TopologicalOrder::Early);
    watch.stop();
    consume(result);
}
