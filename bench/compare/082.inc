void run(int mode) {
    int n = mode ? 500000 : 100000;
    vector<vector<int>> g(n + 1);
    if (!mode) {
        for (int i = 0; i < n * 3; ++i) g[1 + rng() % n].push_back(1 + rng() % n);
    } else {
        for (int u = 1; u < n; ++u) g[u].push_back(u + 1);
        if (mode == 1) {
            for (int u = 1; u < n; ++u) g[u].push_back(u + 1 + rng() % (n - u));
        } else {
            g[n].push_back(1);
            for (int u = 1; u <= n; ++u) g[u].push_back(u);
        }
    }
    watch.start();
    Scc s(g);
    watch.split();
    auto dag = s.condensation(g);
    watch.stop();
    consume(s.count);
    consume(s.id);
    consume(dag);
}
