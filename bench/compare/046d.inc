void run(int mode) {
    int n = mode == 0 ? 5101 : mode == 1 ? 157 : 16012;
    constexpr int m = 188000;
    vector<array<int, 3>> e;
    if (mode == 2) {
        int v = 1000000000031LL, h = n / 2;
        for (int i = 1; i < n; ++i)
            if (i != h) {
                e.push_back({i, i + 1, v});
                e.push_back({i, i + 1, -v});
            }
        e.push_back({h, h + 1, 0});
        while (ssize(e) < m) {
            int a = (rng() & 1) ? 0 : h;
            int x = a + 1 + rng() % h, y = a + 1 + rng() % h;
            int z = v + rng() % 100000000000000000ULL;
            e.push_back({x, y, rng() & 1 ? z : -z});
        }
        shuffle(e.begin(), e.end(), rng);
    } else {
        for (int i = 0; i < m; ++i) {
            int x = rng() % n + 1, y = rng() % n + 1;
            if (i < n - 1) x = i + 1, y = i + 2;
            int w = mode ? LLONG_MIN + i * (LLONG_MAX / m) : (int)rng();
            e.push_back({x, y, w});
        }
    }
    watch.start();
    auto z = minimum_spanning_width(n, move(e));
    assert(z);
    if (mode == 1) assert(*z == (i128)(n - 2) * (LLONG_MAX / m));
    if (mode == 2) assert(*z == 1000000000031LL);
    consume(z.value_or(-1));
}
