void run(int mode) {
    int n = mode == 0 ? 100000 : mode == 1 ? 80000 : 1800;
    vector<array<int, 2>> e;
    if (mode == 0) {
        for (int i = 1; i <= 800; ++i)
            for (int j = 1; j < i; ++j) e.push_back({101 * i, 101 * j});
    } else if (mode == 1) {
        for (int i = 2; i <= n; ++i)
            for (int j = 1; j <= 9; ++j)
                e.push_back({i, 1 + (int)(rng() % min(i - 1, 512LL))});
    } else {
        for (int i = 1; i <= n; ++i)
            for (int j = 1; j < i; ++j)
                if (rng() % 4 == 0) e.push_back({i, j});
    }
    shuffle(e.begin(), e.end(), rng);
    watch.start();
    int ans = count_triangles(n, e);
    watch.stop();
    consume(ans);
}
