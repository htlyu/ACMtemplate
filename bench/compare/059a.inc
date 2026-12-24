void run(int mode) {
    int n = 32767, m = 16384, q = 30000, C = 320;
    vector<pair<int, int>> a(n + 1);
    for (auto& [v, w] : a) v = rng() % 83, w = int64_t(rng() % 3000000) - 300000;
    vector<array<int, 3>> ops(q);
    for (auto& [l, r, c] : ops) {
        l = mode == 0 ? m - int64_t(rng() % 5) : 1 + rng() % m;
        r = mode == 1 ? m + rng() % 5 : m + rng() % m;
        c = mode == 2 ? (l % 17 ? 8 : C) : C;
    }
    watch.start();
    auto v = range_knapsack(a, ops);
    watch.stop();
    consume(v);
}
