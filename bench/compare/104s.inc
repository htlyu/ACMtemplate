void run(int mode) {
    int n = 2 + 2 * mode, reps = mode == 0 ? 18000 : mode == 1 ? 9000 : 3000;
    vector a(reps, vector(n + 1, vector<int>(n + 1))), b = a;
    for (int q = 0; q < reps; ++q)
        for (int i = 1; i <= n; ++i)
            for (int j = 1; j <= n; ++j) {
                a[q][i][j] = int64_t(rng());
                b[q][i][j] = int64_t(rng());
            }
    watch.start();
    for (int q = 0; q < reps; ++q) consume(balanced_assignment(a[q], b[q]));
    watch.stop();
}
