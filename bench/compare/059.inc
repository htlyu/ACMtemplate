void run(int mode) {
    int n = mode ? 24000 : 9000, q = mode ? 45000 : 14000, cap = mode ? 320 : 160;
    vector<pair<int, int>> a(n + 1);
    vector<array<int, 3>> ask(q);
    for (auto& [v, w] : a) v = rng() % (cap / 4 + 1), w = (int)(rng() % 3000000) - 300000;
    for (auto& [l, r, c] : ask) {
        l = 1 + rng() % n,
        r = mode == 2 ? l + rng() % min(16LL, n - l + 1) : 1 + rng() % n;
        if (l > r) swap(l, r);
        c = rng() % (cap + 1);
    }
    watch.start();
    consume(range_knapsack(a, ask));
}
