void run(int mode) {
    int n = mode == 0   ? 40000
            : mode == 1 ? 160000
                        : 260000,
        m = mode == 0 ? 50000 : 150000;
    vector<int> a(n + 1);
    for (int& x : a) x = rng() % 100000;
    vector<pair<int, int>> q(m);
    for (auto& [x, y] : q) {
        x = 1 + rng() % n;
        y = 1 + rng() % n;
        if (x > y) swap(x, y);
        if (mode == 2) y = min(n, x + (int)(rng() % 48));
    }
    int sum = 0;
    watch.start();
    consume(mo(
        n, q, [&](int i) { sum += a[i]; }, [&](int i) { sum -= a[i]; },
        [&](int i) { return sum + i; }));
}
