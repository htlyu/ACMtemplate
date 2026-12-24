void run(int mode) {
    int n = mode == 0 ? 26000 : 65000, m = mode == 0 ? 30000 : 62000;
    vector<int> a(n + 1);
    vector<vector<int>> g(n + 1);
    for (int i = 1; i <= n; ++i) {
        a[i] = mode == 0 ? (int)(rng() % 1500) - 750 : rng() % n;
        if (i > 1) {
            int j = mode == 2 ? i - 1 : 1 + rng() % (i - 1);
            g[i].push_back(j);
            g[j].push_back(i);
        }
    }
    vector<pair<int, int>> q(m);
    for (auto& [x, y] : q) x = 1 + rng() % n, y = 1 + rng() % n;
    watch.start();
    Hld h(g);
    watch.split();
    consume(path_distinct(h, a, q));
}
