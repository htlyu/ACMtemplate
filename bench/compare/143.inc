void run(int mode) {
    int n = mode == 0 ? 120000 : mode == 1 ? 350000 : 210000;
    vector<vector<int>> g(n + 1);
    vector<int> w(n + 1);
    for (int i = 1; i <= n; i++) {
        int p = mode == 0   ? 1 + rng() % n
                : mode == 1 ? i % n + 1
                            : (i % 4 == 1   ? i + 1
                               : i % 4 == 2 ? i - 1
                                            : i);
        g[i].push_back(p);
        g[p].push_back(i);
        w[i] = (int)(rng() % 1000001) - 300000;
    }
    watch.start();
    Unicyclic t(g);
    watch.split();
    int x = t.independent_set(w);
    watch.stop();
    consume(x);
    consume(t.parent);
    consume(t.component);
    consume(t.order);
    for (auto& r : t.cycles) {
        int m = ssize(r);
        consume(m);
        if (!m) continue;
        int d = m > 1 && r[1] > r.back() ? m - 1 : 1;
        for (int i = 0, j = 0; i < m; i++, j = (j + d) % m) consume(r[j]);
    }
}
