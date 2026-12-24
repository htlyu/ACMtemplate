void run(int mode) {
    int n = mode == 1 ? 80000 : 50000;
    vector<array<int, 4>> records(n);
    for (int i = 0; i < n; i++) {
        auto& [p, x, l, r] = records[i];
        p = mode == 0 ? rng() % (i + 1) : i;
        x = LLONG_MAX;
        l = x - rng() % 7;
        r = x;
        if (mode == 1) {
            x = i % 3 ? 1 : 1LL << (rng() % 63);
            l = 1LL << (rng() % 63);
            r = (1LL << 62) + rng() % 3;
        }
        if (mode == 2) {
            x = LLONG_MAX - rng() % (n + 1);
            l = 1;
            r = (1LL << 62) - 1;
        }
    }
    watch.start();
    FrequencyForest<true> f(LLONG_MAX, false);
    vector<int> root(n + 1);
    for (int i = 1; i <= n; ++i)
        root[i] = f.add(root[records[i - 1][0]], records[i - 1][1]);
    watch.split();
    for (auto [p, x, l, r] : records) {
        consume(f.query(root[p], l, r));
#if BASELINE
        consume(f.largest_mode(root[p]));
#else
        consume(f.mode_key(root[p]));
#endif
    }
    watch.stop();
}
