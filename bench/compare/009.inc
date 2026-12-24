void run(int mode) {
    int n = mode == 0 ? 250000 : mode == 1 ? 1500000 : 1000000;
    int q = mode == 1 ? 2000000 : 1000000;
    vector<pair<int, int>> op(mode == 2 ? 0 : q);
    for (auto& [x, y] : op) {
        x = 1 + rng() % n;
        y = 1 + rng() % n;
    }
    watch.start();
    QueueDsu d(n);
    watch.split();
    if (mode == 2) {
        for (int i = 1; i < n; ++i) consume(d.append(i, i + 1));
        for (int i = 1; i <= n; ++i) consume(d.between(i, n));
        return;
    }
    for (int i = 0; i < q; ++i) {
        auto [x, y] = op[i];
        if (i % 2)
            consume(d.append(x, y));
        else
            consume(d.between(x, y));
    }
}
