void run(int mode) {
    int m = mode == 0 ? 14000 : mode == 1 ? 80000 : 55000;
    int k = mode == 1 ? m - m / 10 : m / 3;
    vector<pair<int, int>> a(m);
    for (auto& [u, v] : a) {
        u = mode == 2 ? int64_t(rng()) : int64_t(rng() % 20000001) - 10000000;
        v = mode == 2 ? LLONG_MAX / 2 + rng() % (LLONG_MAX / 3) : 1 + rng() % 1000000;
    }
    watch.start();
    auto top = max_ratio(a, k);
    watch.stop();
    assert(isfinite(top));
    consume(llroundl(top * 1e10L));
}
