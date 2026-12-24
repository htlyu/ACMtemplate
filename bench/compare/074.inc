void run(int mode) {
    int n = mode == 1 ? 5400 : mode == 2 ? 4200 : 3000;
    vector<vector<int>> g(n + 1, vector<int>(n + 1, LLONG_MAX));
    if (mode == 2) {
        for (int i = 2; i <= n / 2; ++i) g[i - 1][i] = i % 2 ? 0 : LLONG_MAX / n;
    } else {
        for (int i = 1; i <= n; ++i)
            for (int j = 1; j <= n; ++j) g[i][j] = mode ? rng() % 2 : rng() % 1000000000;
    }
    watch.start();
    auto ans = dense_dijkstra(g, 1);
    watch.stop();
    consume(ans);
}
