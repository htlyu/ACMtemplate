void run(int mode) {
    int n = mode == 2 ? 14 : 12,
        d = mode == 0   ? 4
            : mode == 1 ? 5
                        : 3,
        reps = mode == 2 ? 48 : 120;
    vector a(reps, vector(n + 1, vector<int>(n + 1))), b = a;
    vector<i128> answer(reps);
    for (int t = 0; t < reps; ++t) {
        vector<int> x(n), y(n);
        iota(x.begin(), x.end(), 1);
        y = x;
        shuffle(x.begin(), x.end(), rng);
        shuffle(y.begin(), y.end(), rng);
        int h = 200000 + rng() % 100000;
        int w = 1 + rng() % 3000;
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j) {
                int fee = t % 2 ? i - j : 0;
                a[t][x[i]][y[j]] = fee - (i == j                       ? 0
                                          : mode == 2 && i / d < j / d ? w
                                                                       : h);
                b[t][x[i]][y[j]] =
                    fee - ((i / d + 1) * d <= n && j == i / d * d + (i + 1) % d ? 0 : h);
            }
        if (t % 3 == 1) swap(a[t], b[t]);
        answer[t] = -h;
    }
    watch.start();
    for (int i = 0; i < reps; ++i) {
        i128 ans = balanced_assignment(a[i], b[i]);
        assert(ans == answer[i]);
        consume(ans);
    }
    watch.stop();
}
