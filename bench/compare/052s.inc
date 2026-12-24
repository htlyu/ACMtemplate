void run(int mode) {
    int n = mode == 0 ? 110000 : 85000, m = mode == 0 ? 4500 : 80000;
    vector<int> a(n + 1), pool(n / 2);
    for (int& x : pool) x = (int)rng();
    for (int i = 1; i <= n; ++i)
        a[i] = mode == 1 ? (int)(rng() % 7) - 3 : pool[rng() % pool.size()];
    vector<pair<int, int>> q(m);
    for (auto& [x, y] : q) {
        x = 1 + rng() % n;
        y = 1 + rng() % n;
        if (x > y) swap(x, y);
        if (mode == 2) y = min(n, x + (int)(rng() % 35));
    }
    watch.start();
    consume(equal_span(a, q));
}
