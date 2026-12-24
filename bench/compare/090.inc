void run(int mode) {
    int n = mode == 0 ? 100000 : mode == 1 ? 900 : 180000;
    vector<array<int, 2>> e;
    if (mode == 1) {
        for (int i = 1; i <= n; ++i)
            for (int j = 1; j < i; ++j) e.push_back({i, j});
        shuffle(e.begin(), e.end(), rng);
    } else {
        int m = mode == 0 ? 300000 : 900000;
        for (int i = 0; i < m; ++i) {
            int x = mode == 0 ? rng() % n + 1 : rng() % 5 + 1;
            int y = mode == 0 ? rng() % n + 1 : rng() % 4000 + 1;
            if (rng() & 1) swap(x, y);
            e.push_back({x, y});
        }
    }
    watch.start();
    int result = count_triangles(n, e);
    watch.stop();
    consume(result);
}
