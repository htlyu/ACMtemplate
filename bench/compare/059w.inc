void run(int mode) {
    int n = mode == 0 ? 18000 : 16000, q = mode == 0 ? 29000 : 40000,
        cap = mode == 0 ? 400 : 256;
    vector<pair<int, int>> a(n + 1);
    vector<array<int, 3>> ask(q);
    for (auto& [v, w] : a) {
        v = mode == 1 ? 0 : rng() % 81;
        w = (int)(rng() % 3000000) - 300000;
    }
    for (auto& [l, r, c] : ask) {
        l = 1 + rng() % n, r = 1 + rng() % n;
        if (l > r) swap(l, r);
        c = mode == 0 && rng() % 100 ? rng() % 13 : cap;
        if (mode == 2) l = 1 + rng() % 8000, r = 8192 + rng() % 7808;
    }
    watch.start();
    consume(range_knapsack(a, ask));
}
