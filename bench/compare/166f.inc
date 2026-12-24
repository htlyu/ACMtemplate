void run(int mode) {
    int m = mode == 0 ? 14000 : mode == 1 ? 80000 : 55000;
    int k = mode == 1 ? m - m / 10 : m / 3;
    vector<pair<int, int>> a(m);
    for (auto& [u, v] : a) {
        u = mode == 2 ? int64_t(rng()) : int64_t(rng() % 20000001) - 10000000;
        v = mode == 2 ? LLONG_MAX / 2 + rng() % (LLONG_MAX / 3) : 1 + rng() % 1000000;
    }
    int n = mode == 0 ? 520 : mode == 1 ? 1200 : 900;
    int len = mode == 2 ? 13 : 29;
    vector<int> x(n + 1), b(n + 1);
    for (int i = 1; i <= n; ++i) {
        x[i] = mode == 0   ? x[i - 1] + 1 + rng() % 50
               : mode == 1 ? rng() % 5000000
                           : rng() % 7;
        b[i] = mode == 2 ? 11 : 1 + rng() % 80;
    }
    watch.start();
    auto top = max_ratio(a, k);
    auto [score, path] = min_ratio_route(x, b, len);
    watch.stop();
    assert(isfinite(top));
    consume(llroundl(top * 1e10L));
    long double price = 0;
    int gain = 0, last = 0;
    for (int i : path) {
        assert(last < i && i <= n);
        price += sqrtl(abs(x[i] - x[last] - len));
        gain += b[i];
        last = i;
    }
    assert(last == n && abs(price / gain - score) < 1e-11L);
    consume(llroundl(score * 1e10L));
    consume(llroundl(price / gain * 1e10L));
}
