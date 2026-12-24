void run(int mode) {
    int n = 75000, q = 90000;
    vector<int> a(n + 1);
    vector<pair<int, int>> ask(q);
    for (int i = 1; i <= n; ++i)
        a[i] = mode == 0 ? i % 5 : mode == 1 ? (int)rng() : rng() % 173;
    for (auto& [l, r] : ask) {
        l = 1 + rng() % n;
        r = 1 + rng() % n;
        if (l > r) swap(l, r);
        if (mode == 2) r = min(n, l + (int)(rng() % 75));
    }
    watch.start();
    RangeMode data(a);
    watch.split();
    for (auto [l, r] : ask) consume(data.query(l, r));
}
