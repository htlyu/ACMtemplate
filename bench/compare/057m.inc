void run(int mode) {
    int n = mode == 0 ? 12000 : mode == 1 ? 14999 : 16387;
    int d = mode == 0 ? 3 : mode == 1 ? 7 : 8;
    vector a(n + 1, vector<int>(d + 1));
    vector<int> order(n);
    iota(order.begin(), order.end(), 0LL);
    ranges::shuffle(order, rng);
    for (int i = 1; i <= n; i++) {
        int x = order[i - 1];
        for (int j = 1; j <= d; j++) {
            if (mode == 0) a[i][j] = j * x - 17 * j;
            if (mode == 1) a[i][j] = (x / 211) * 211 + rng() % 211;
            if (mode == 2) a[i][j] = j == 1 ? x : j == 2 ? -x : (int)rng();
        }
    }
    vector<pair<int, int>> probe(100000);
    for (auto& [i, j] : probe) i = 1 + rng() % n, j = 1 + rng() % n;
    watch.start();
    auto s = strict_dominance(a);
    watch.split();
    for (int i = 1; i <= n; ++i) {
        int count = 0;
        for (u64 x : s[i].w) count += popcount(x);
        consume(count);
    }
    for (auto [i, j] : probe) consume(s[i][j]);
}
