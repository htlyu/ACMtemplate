void run(int mode) {
    int n = mode == 0 ? 216 : mode == 1 ? 416 : 640;
    int m = n + n / 7, r = mode == 2 ? n / 2 : n;
    vector<int> x(n + 1);
    for (int j = 1; j <= n; j++)
        if (mode != 2 || j % 2 == 0) x[j] = int64_t(rng() % 37) - 18;
    vector a(m + 1, vector<long double>(n + 2));
    for (int i = 1; i <= m; i++) {
        if (i > r) {
            a[i] = a[1 + rng() % r];
        } else if (mode == 2) {
            a[i][2 * i] = 1;
        } else {
            for (int j = 1; j <= n; j++) {
                a[i][j] = i == j ? 3 * n : int64_t(rng() % 5) - 2;
                a[i][n + 1] += a[i][j] * x[j];
            }
        }
        if (mode == 2 && i <= r) a[i][n + 1] = x[2 * i];
    }
    for (int i = 1; i <= m; i++) {
        int e = int64_t(rng() % 301) - 150;
        for (auto& z : a[i]) z = ldexp(z, e);
    }
    shuffle(a.begin() + 1, a.end(), rng);
    watch.start();
    auto ans = gauss(a, n);
    watch.stop();
    assert(ans.rank == r && ans.x && ans.unique() == (r == n));
    consume(ans.rank);
    for (int j = 1; j <= n; j++) {
        auto value = ans.x->at(j);
        assert(abs(value - x[j]) < 1e-8L);
        consume(llround(value));
    }
}
