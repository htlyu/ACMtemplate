void run(int mode) {
    int n = mode == 0   ? 500000
            : mode == 1 ? 1300
                        : 125000,
        m = mode == 0   ? 3200
            : mode == 1 ? 230000
                        : 160000;
    vector<int> a(n + 1);
    for (int& x : a) x = rng() % 100000;
    vector<pair<int, int>> q(m);
    for (auto& [x, y] : q) {
        x = 1 + rng() % n;
        y = 1 + rng() % n;
        if (x > y) swap(x, y);
        if (mode == 2) {
            x = 1 + rng() % 5000;
            y = n - rng() % 5000;
        }
    }
    int sum = 0;
    watch.start();
    consume(mo(
        n, q, [&](int i) { sum += a[i]; }, [&](int i) { sum -= a[i]; },
        [&](int i) { return sum + i; }));
}
