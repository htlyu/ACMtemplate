void run(int mode) {
    int n = mode == 0 ? 240 : mode == 1 ? 85 : 145;
    int k = mode == 0 ? 0 : mode == 1 ? 1 : (1 << 23) - 1;
    vector<array<int, 3>> e;
    for (int i = 1; i <= n; ++i) e.push_back({i, i % n + 1, mode == 2 ? 0LL : 1LL});
    if (mode == 2)
        e.push_back({1, n, 7});
    else
        for (int i = 0; i < (mode ? 60000 : 15000); ++i)
            e.push_back({1 + (int)(rng() % (mode ? 10 : n)),
                         1 + (int)(rng() % (mode ? 10 : n)), (int)(rng() % 100000)});
    watch.start();
    auto d = discount_paths(n, e, k);
    watch.stop();
    consume(d);
}