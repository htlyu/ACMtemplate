void run(int mode) {
    int n = mode == 0 ? 90000 : 60000, m = mode == 0 ? 3500 : 65000;
    vector<int> a(n + 1);
    vector<vector<int>> g(n + 1);
    for (int i = 1; i <= n; ++i) {
        a[i] = (int)rng();
        if (i > 1) {
            int j = mode == 0 ? i / 2 : mode == 1 ? 1 : 1 + rng() % (i - 1);
            g[i].push_back(j);
            g[j].push_back(i);
        }
    }
    vector<pair<int, int>> q(m);
    for (auto& [x, y] : q) {
        x = 1 + rng() % n;
        y = mode == 2 ? x : 1 + rng() % n;
    }
    watch.start();
    Hld h(g);
    watch.split();
    consume(path_distinct(h, a, q));
}
