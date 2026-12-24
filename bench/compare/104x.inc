void run(int mode) {
    int n = mode == 1 ? 12 : 10, reps = mode == 0 ? 1200 : mode == 1 ? 300 : 600;
    vector a(reps, vector(n + 1, vector<int>(n + 1))), b = a;
    vector<i128> answer(reps);
    for (int q = 0; q < reps; ++q) {
        vector<int> x(n), y(n);
        iota(x.begin(), x.end(), 1);
        iota(y.begin(), y.end(), 1);
        shuffle(x.begin(), x.end(), rng);
        shuffle(y.begin(), y.end(), rng);
        int z = 1 + rng() % 1000000000, k = n / 2, p = 1 + q % (k - 1);
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j) {
                if (mode == 0)
                    b[q][x[i]][y[j]] = j < p ? z : -z;
                else if (mode == 1) {
                    a[q][x[i]][y[j]] = i == j ? 0 : -z;
                    b[q][x[i]][y[j]] = (i + 1) % n == j ? 0 : -z;
                } else {
                    int h = (x[i] - n / 2) * z + (y[j] - n / 2) * z;
                    a[q][x[i]][y[j]] = h;
                    b[q][x[i]][y[j]] = h + (j < p ? z : -z);
                }
            }
        answer[q] = mode == 1 ? -z : (2 * p - k) * z + (mode == 2 ? n * z : 0);
    }
    watch.start();
    for (int q = 0; q < reps; ++q) {
        auto v = balanced_assignment(a[q], b[q]);
        assert(v == answer[q]);
        consume(v);
    }
    watch.stop();
}
