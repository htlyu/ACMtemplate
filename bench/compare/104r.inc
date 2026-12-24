void run(int mode) {
    int n = 14, reps = 54;
    vector a(reps, vector(n + 1, vector<int>(n + 1))), b = a;
    vector<i128> ans(reps);
    for (int it = 0; it < reps; ++it) {
        vector<int> x(n), y(n);
        iota(x.begin(), x.end(), 1);
        iota(y.begin(), y.end(), 1);
        shuffle(x.begin(), x.end(), rng);
        shuffle(y.begin(), y.end(), rng);
        int w = 1 + rng() % 100000, V = 3 * w + 1;
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j) {
                a[it][x[i]][y[j]] = i == j ? 0 : mode == 1 && i / 2 < j / 2 ? -w : -V;
                b[it][x[i]][y[j]] = (i ^ 1) == j ? 0 : -V;
            }
        a[it][x[0]][y[2]] = -w;
        if (mode == 2) a[it][x[2]][y[1]] = -w;
        ans[it] = mode == 2 ? -2 * w : -V;
    }
    watch.start();
    for (int it = 0; it < reps; ++it) {
        auto c = balanced_assignment(a[it], b[it]);
        assert(c == ans[it]);
        consume(c);
    }
    watch.stop();
}
