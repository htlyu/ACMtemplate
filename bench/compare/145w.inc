void run(int mode) {
    int n = mode == 1 ? 262144 : 150000, q = mode == 1 ? 90000 : 140000;
    vector<vector<int>> g(n + 1);
    auto edge = [&](int u, int v) {
        g[u].push_back(v);
        g[v].push_back(u);
    };
    vector<int> w(n + 1);
    int last = 1;
    if (mode == 1) {
        for (int s = 1; s < n;) {
            int b = min(n - s, (n - s + 1) / 2 + 1);
            for (int i = s; i < s + b; i++) edge(i, i + 1);
            w[s] = 1;
            last = s;
            if (s + b < n) edge(s, s + b + 1);
            s += b + 1;
        }
    } else
        for (int i = 2; i <= n; i++) {
            edge(i, mode == 0 ? 1 : 1 + rng() % (i - 1));
            w[i] = mode == 0 ? 1 : -1;
        }
    vector<pair<int, int>> ops(q);
    for (int i = 0; i < q; i++)
        ops[i] = {mode == 1 ? last : 1 + rng() % n, mode == 1   ? 2 * (i % 2)
                                                    : mode == 2 ? -1 - i
                                                                : i % 1000};
    watch.start();
    DynamicIndependentSet t(g, w);
    watch.split();
    consume(t.best());
    for (auto [u, v] : ops) t.set(u, v), consume(t.best());
}
