void run(int mode) {
    int n = mode == 0 ? 5600 : mode == 1 ? 340 : 7000;
    vector<array<int, 3>> e;
    if (!mode) {
        for (int i = 1; i < n; i += 2) e.push_back({i, i + 1, -1});
        for (int i = n - 2; i >= 2; i -= 2) e.push_back({i, i + 1, -1});
    } else if (mode == 1) {
        for (int i = 1; i <= n; ++i)
            for (int j = 1; j <= n; ++j)
                if (i != j) e.push_back({i, j, -1});
    } else {
        for (int i = 1; i <= n; ++i) e.push_back({i, i % n + 1, -1});
    }
    WeightedGraph g(n + 1);
    for (auto [u, v, w] : e) g[u].push_back({v, w});
    watch.start();
    auto a = bellman_ford(n, e, 1);
    auto b = spfa(g, 1);
    watch.stop();
    consume(a);
    consume(b);
}
