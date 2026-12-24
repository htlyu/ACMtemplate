void run(int mode) {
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
    for (int i = 0; i < m; ++i) {
        auto [x, y] = a[i];
        answer[i] = argmin_int(l, r, [&](int z) {
            return z < x ? 2 * ((i128)x - z) : z > y ? (i128)z - y : 0;
        });
    }
    watch.stop();
    for (int i = 0; i < m; ++i) assert(answer[i] == clamp(a[i].first, l, r));
    consume(answer);
}
