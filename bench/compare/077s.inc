void run(int mode) {
    int n = mode == 1 ? 145000 : mode == 2 ? 4800 : 45000;
    int m = mode == 1 ? 580000 : 205000;
    int s = mode == 1 ? 0 : 1;
    WeightedGraph g(n + 1);
    if (mode == 2) {
        for (int i = n; i >= 2; --i) g[1].push_back({i, 0});
        for (int i = 1; i < n; ++i) g[i].push_back({i + 1, -1});
    } else {
        vector<int> p(n + 1);
        for (int& x : p) x = (int)(rng() % 100000) - 50000;
        for (int i = 1; i <= m; ++i) {
            int u = i < n ? i : rng() % n + 1;
            int v = i < n ? i + 1 : rng() % n + 1;
            int w = (int)(rng() % 1000) + p[v] - p[u];
            g[u].push_back({v, w});
        }
    }
    watch.start();
    auto a = spfa(g, s);
    watch.stop();
    consume(a);
}
