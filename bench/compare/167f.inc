void run(int mode) {
    int n = mode == 0 ? 24000 : mode == 1 ? 85000 : 37000;
    vector<array<long double, 3>> peak(n);
    for (auto& [x, y, s] : peak) {
        x = (int64_t(rng() % 250000) - 125000) / 100.L;
        y = x + (mode == 2 ? rng() % 1200 : 0);
        s = 1 + rng() % 100;
    }
    vector<long double> arg(n);
    int m = mode == 0 ? 95000 : mode == 1 ? 340000 : 180000;
    int l = mode == 0 ? -1000000000 : LLONG_MIN, r = mode == 0 ? 1000000000 : LLONG_MAX;
    vector<pair<int, int>> a(m);
    vector<int> answer(m);
    for (auto& [x, y] : a) {
        x = mode == 0 ? int64_t(rng() % 2200000000) - 1100000000 : int64_t(rng());
        y = mode == 2 ? int64_t(rng()) : x;
        if (x > y) swap(x, y);
    }
    watch.start();
    for (int i = 0; i < n; ++i) {
        auto [x, y, s] = peak[i];
        arg[i] = argmax_real(-1000, 1000, [&](long double z) {
            return z < x ? (z - x) * s : z > y ? y - z : 0;
        });
    }
    for (int i = 0; i < m; ++i) {
        auto [x, y] = a[i];
        answer[i] = argmin_int(l, r, [&](int z) {
            return z < x ? 2 * ((i128)x - z) : z > y ? (i128)z - y : 0;
        });
    }
    watch.stop();
    for (int i = 0; i < n; ++i) {
        auto [x, y, s] = peak[i];
        long double v = arg[i];
        assert(v >= clamp(x, -1000.L, 1000.L) - 1e-10L &&
               v <= clamp(y, -1000.L, 1000.L) + 1e-10L);
        consume(llroundl((mode == 2 ? max({0.L, x - v, v - y}) : v) * 1e8L));
    }
    for (int i = 0; i < m; ++i) assert(answer[i] == clamp(a[i].first, l, r));
    consume(answer);
}
