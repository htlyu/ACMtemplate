void run(int mode) {
    int n = mode == 0 ? 14 : 18;
    int reps = mode == 0 ? 10 : mode == 1 ? 1 : 6;
    vector a(reps, vector(n + 1, vector<int>(n + 1))), b = a;
    for (int k = 0; k < reps; ++k) {
        vector<int> p(n + 1);
        iota(p.begin(), p.end(), 0);
        shuffle(p.begin() + 1, p.end(), rng);
        for (int i = 1; i <= n; ++i)
            for (int j = 1; j <= n; ++j) {
                if (!mode) {
                    a[k][i][j] = int64_t(rng() % 2000000001) - 1000000000;
                    b[k][i][j] = int64_t(rng() % 2000000001) - 1000000000;
                } else if (mode == 1) {
                    a[k][i][j] = LLONG_MIN + int64_t(rng() % 500000);
                    b[k][i][j] = LLONG_MAX - int64_t(rng() % 500000);
                } else {
                    a[k][i][j] = p[i] == j ? 0 : -1000;
                    b[k][i][j] = p[((i - 1) ^ 1) + 1] == j ? 0 : -1000;
                }
            }
    }
    watch.start();
    for (int k = 0; k < reps; ++k) {
        i128 ans = balanced_assignment(a[k], b[k]);
        if (mode == 2) assert(ans == -1000);
        consume(ans);
    }
}
