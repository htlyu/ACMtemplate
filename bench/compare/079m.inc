void run(int mode) {
    int n = mode == 0 ? 290 : mode == 1 ? 455 : 400;
    vector a(n + 1, vector<int>(n + 1, LLONG_MAX)), b = a;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j) {
            if (mode == 2 && (rng() & 3)) continue;
            a[i][j] = (int)(rng() % 2000000) - (mode == 1 ? 0 : 1000000);
            b[i][j] = (int)(rng() % 2000000) - (mode == 1 ? 0 : 1000000);
        }
    watch.start();
    auto c = min_plus(a, b);
    watch.stop();
    consume(c);
}
