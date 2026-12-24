void run(int mode) {
    int n = mode == 0 ? 33000 : 70000, m = mode == 0 ? 38000 : 68000;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; ++i)
        a[i] = mode == 0 ? (int)(rng() % 5000) : mode == 1 ? (int)(rng() % n) : LLONG_MAX;
    vector<pair<int, int>> q(m);
    for (auto& [x, y] : q) {
        x = 1 + rng() % n;
        y = 1 + rng() % n;
        if (x > y) swap(x, y);
    }
    watch.start();
    consume(equal_span(a, q));
    consume(max_frequency_product(a, q));
}
