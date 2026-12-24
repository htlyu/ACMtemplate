void run(int mode) {
    int n = mode == 0 ? 72 : mode == 1 ? 66 : 228;
    int p = mode == 1 ? LLONG_MAX : 998244353;
    u64 exponent = mode == 0 ? 1000000007ULL : mode == 1 ? ~0ULL : 1ULL << 47;
    Matrix a(n, n, p);
    for (int i = 1; i <= n; i++) {
        if (mode == 2)
            a[i][i % n + 1] = -i;
        else
            for (int j = 1; j <= n; j++)
                a[i][j] = mode ? int64_t(rng()) : int64_t(rng() % (2 * p)) - p;
    }
    watch.start();
    auto c = a.pow(exponent);
    watch.stop();
    consume(c.a);
}
