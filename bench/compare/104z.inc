void run(int mode) {
    int n = 12 + 2 * mode, g = mode == 2 ? 5 : 4, r = n / g * g;
    int reps = mode == 0 ? 72 : mode == 1 ? 24 : 8;
    vector a(reps, vector(n + 1, vector<int>(n + 1))), b = a;
    vector<i128> ans(reps);
    for (int t = 0; t < reps; ++t) {
        vector<int> x(n), y(n);
        iota(x.begin(), x.end(), 1);
        y = x;
        shuffle(x.begin(), x.end(), rng);
        shuffle(y.begin(), y.end(), rng);
        int h = 500000 + rng() % 10000, w = 1 + rng() % 300;
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j) {
                int d = t % 3 ? i - j : 0;
                a[t][x[i]][y[j]] = d - (i == j ? 0 : i % g == j % g ? w : h);
                b[t][x[i]][y[j]] = d - (i < r && j < r && (i + 1) % g == j % g ? 0 : h);
            }
        if (t & 1) swap(a[t], b[t]);
        ans[t] = -h;
    }
    watch.start();
    for (int t = 0; t < reps; ++t) {
        auto z = balanced_assignment(a[t], b[t]);
        assert(z == ans[t]);
        consume(z);
    }
    watch.stop();
}