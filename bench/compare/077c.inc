void run(int mode) {
    int n = mode == 1 ? 7500 : 5500;
    vector<array<int, 3>> e;
    int p = n / 4;
    if (!mode) {
        for (int i = 1; i < p; ++i) e.push_back({i, i + 1, -1});
        for (int i = n - 1; i >= p; --i) e.push_back({i, i + 1, -1});
    } else if (mode == 1) {
        for (int i = n - 1; i >= p; --i) e.push_back({i, i + 1, -1});
        for (int i = 1; i < p; ++i) e.push_back({i, i + 1, -1});
        for (int i = 1; i + 1 < n; i += 3) e.push_back({i, i + 2, 0});
    } else {
        for (int i = 1; i < n; i += 2) e.push_back({i, i + 1, -1});
        for (int i = 2; i < n; i += 2) e.push_back({i, i + 1, -1});
    }
    watch.start();
    consume(bellman_ford(n, e, 1));
}