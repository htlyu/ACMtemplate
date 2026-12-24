void run(int mode) {
    int n = mode == 0 ? 1800 : mode == 1 ? 4500 : 3500;
    vector<vector<int>> g(n + 1, vector<int>(n + 1, LLONG_MAX));
    for (int i = 2; i <= n; ++i)
        for (int j = 1; j < i; ++j) {
            if (mode == 2 && (j + 1 != i || i == n)) continue;
            int w = mode == 0   ? (int)(rng() % 100000) - 50000
                    : mode == 1 ? (int)rng()
                                : LLONG_MIN;
            g[i][j] = g[j][i] = w;
        }
    watch.start();
    auto a = prim(g);
    watch.stop();
    consume(bool(a));
    consume(a.value_or(0));
}
