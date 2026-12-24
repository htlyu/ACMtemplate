void run(int mode) {
    int n = mode == 0 ? 360 : mode == 1 ? 440 : 400;
    vector<array<int, 3>> e;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j < i; ++j) {
            int w = mode == 0   ? 1
                    : mode == 1 ? (int)(rng() % 1000000000)
                                : 1LL << min(56LL, (n - i) / 7);
            e.push_back({i, j, w});
        }
    watch.start();
#if BASELINE
    Floyd f(n, e, true);
    watch.stop();
    consume(f.min_cycle);
    consume(f.dist);
#else
    auto [c, d] = min_cycle(n, e);
    watch.stop();
    consume(c);
    consume(d);
#endif
}
