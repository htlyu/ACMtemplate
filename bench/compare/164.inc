void run(int mode) {
    int n = mode == 0   ? 120000
            : mode == 1 ? 1350000
                        : 410000,
        t = mode == 0   ? 42
            : mode == 1 ? 7
                        : 24;
    vector<vector<int>> a(t, vector<int>(n + 1));
    vector<int> k(t), ans(t);
    for (int j = 0; j < t; ++j) {
        for (int i = 1; i <= n; ++i)
            a[j][i] = mode == 0    ? int64_t(rng() % 100000)
                      : mode == 1  ? int64_t(rng())
                      : j % 4 == 0 ? i
                      : j % 4 == 1 ? -i
                      : j % 4 == 2 ? min(i, n - i)
                                   : 0;
        k[j] = mode == 2 ? (j % 3 == 0 ? 1 : j % 3 == 1 ? n : n / 2) : 1 + rng() % n;
    }
    watch.start();
    for (int j = 0; j < t; ++j) ans[j] = kth_smallest(a[j], 1, n, k[j]).value();
    watch.stop();
    for (int j = 0; j < t; ++j) {
        assert(a[j][k[j]] == ans[j]);
        for (int i = 1; i <= n; ++i)
            assert(i < k[j] ? a[j][i] <= ans[j] : a[j][i] >= ans[j]);
    }
    consume(ans);
}
