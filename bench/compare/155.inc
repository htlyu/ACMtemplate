void run(int mode) {
    int n = mode == 0 ? 152 : mode == 1 ? 278 : 530;
    int m = n + 15, k = n - 13, p = mode == 1 ? LLONG_MAX - 28 : 1000000007;
    Matrix a(n, m, p), b(m, k, p);
    for (auto mat : {&a, &b})
        for (int i = 1; i <= mat->rows; i++)
            for (int j = 1; j <= mat->cols; j++) {
                if (mode == 2 && mat == &a && rng() % 32) continue;
                if (mode == 0)
                    (*mat)[i][j] = int64_t(rng() % (2 * p)) - p;
                else
                    (*mat)[i][j] = rng() % 9 ? int64_t(rng()) : LLONG_MIN;
            }
    watch.start();
    auto c = a * b;
    watch.stop();
    consume(c.a);
}
