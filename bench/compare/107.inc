void run(int mode) {
    int n = mode == 0 ? 11000 : mode == 1 ? 16500 : 14000;
    vector<array<int, 2>> edges;
    if (mode == 0)
        for (int i = 1; i < n; ++i)
            for (int j = 0; j < 5; ++j) {
                int v = i + 1 + rng() % (n - i);
                edges.push_back({i, v});
            }
    if (mode == 1)
        for (int i = 1; i < n; ++i) edges.push_back({i, i + 1});
    watch.start();
    auto paths = path_cover(n, edges);
    watch.stop();
    vector<int> out(n + 1), seen(n + 1);
    for (auto& p : paths) {
        assert(!p.empty());
        int last = 0;
        for (int u : p) {
            assert(1 <= u && u <= n && !seen[u]);
            seen[u] = 1;
            out[last] = u;
            last = u;
        }
    }
    for (auto [u, v] : edges)
        if (out[u] == v) out[u] = 0;
    for (int u = 1; u <= n; ++u) assert(seen[u] && !out[u]);
    consume(paths.size());
}
