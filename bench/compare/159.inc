void run(int mode) {
    int n = mode == 0 ? 192 : mode == 1 ? 290 : 228;
    int p = mode == 0 ? 1000000006 : LLONG_MAX;
    vector a(n + 1, vector<int>(n + 1));
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= n; j++) {
            if (mode == 0)
                a[i][j] = int64_t(rng() % (2 * p)) - p;
            else if (mode == 1 || j < i - (i % 2 == 0))
                a[i][j] = int64_t(rng());
        }
    if (mode == 2) {
        int x = 0, y = 1;
        for (int i = 0; i < 91; i++) x = exchange(y, x + y);
        for (int i = 1; i <= n; i += 2) {
            a[i][i] = y;
            a[i][i + 1] = a[i + 1][i] = x;
            a[i + 1][i + 1] = y - x;
        }
    }
    watch.start();
    int result = determinant(a, p);
    watch.stop();
    if (mode == 2) assert(result == 1);
    consume(result);
}
