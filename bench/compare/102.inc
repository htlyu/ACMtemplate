void run(int mode) {
    int n = !mode ? 180 : mode == 1 ? 2102 : 90000;
    vector<array<int, 5>> e;
    if (!mode) {
        for (int i = 0; i < 800; ++i) {
            int u = rng() % n + 1, v = rng() % n + 1, c = rng() % 2, w = rng() % 200000;
            e.push_back({u, v, c, c + 1, w - 100000});
            e.push_back({v, u, 0, 2, int64_t(rng() % 30000)});
        }
    } else if (mode == 1) {
        for (int u = 2; u < n; ++u) {
            e.push_back({1, u, 1, 1, -5});
            e.push_back({u, n, 0, 1, 3});
        }
        e.push_back({n, 1, n - 2, n - 2, 0});
    } else {
        for (int i = 1; i <= n; ++i) {
            int j = i % n + 1, c = rng() % 16, w = rng() % 200000000;
            e.push_back({i, j, c, c, w});
            e.push_back({j, i, c, c, 1 - w});
            e.push_back({i, i, 0, c, -w});
        }
    }
    watch.start();
    auto a = bounded_cost_flow(n, e);
    watch.stop();
    assert(a && ssize(a->second) == ssize(e) + 1);
    vector<int> b(n + 1);
    i128 total = 0;
    for (int i = 0; i < ssize(e); ++i) {
        auto [u, v, l, h, w] = e[i];
        int x = a->second[i + 1];
        assert(l <= x && x <= h);
        b[u] += x;
        b[v] -= x;
        total += i128(x) * w;
    }
    for (int x : b) assert(!x);
    assert(a->first == total);
    consume(total);
}
