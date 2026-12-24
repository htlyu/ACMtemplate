void run(int mode) {
    int n = mode == 2 ? 65533 : 50003;
    int m = 5 * n;
    vector<pair<int, int>> edges(m);
    for (int i = 0; i < m; ++i) {
        int x = i % n + 1, y = (i + 1) % n + 1;
        if (mode == 1) {
            x = 1;
            y = 2 + i % (n - 1);
            if (i & 1) swap(x, y);
        }
        if (mode == 2 && i >= n - 1) {
            x = 1;
            y = n;
            if (i & 1) swap(x, y);
        }
        edges[i] = {x, y};
    }
    watch.start();
    RecentForest f(n, m);
    for (auto [x, y] : edges) consume(f.add(x, y));
}
