void run(int mode) {
    int n = mode == 0 ? 90000 : 200000, q = mode == 0   ? 85000
                                            : mode == 1 ? 150000
                                                        : 120000;
    vector<vector<int>> g(n + 1);
    vector<int> w(n + 1);
    for (int i = 1; i <= n; i++) {
        w[i] = mode == 2 ? 1 : (int)(rng() % 500001) - 125000;
        if (i == 1) continue;
        int p = mode == 0 ? 1 + rng() % (i - 1) : mode == 1 ? i / 2 : i - 1;
        g[i].push_back(p);
        g[p].push_back(i);
    }
    vector<pair<int, int>> ops(q);
    for (int i = 0; i < q; i++)
        ops[i] = mode == 2
                     ? pair<int, int>{n - i % 5, i % 2}
                     : pair<int, int>{1 + rng() % n, (int)(rng() % 500001) - 125000};
    watch.start();
    DynamicIndependentSet t(g, w);
    watch.split();
    consume(t.best());
    for (auto [u, v] : ops) t.set(u, v), consume(t.best());
}
