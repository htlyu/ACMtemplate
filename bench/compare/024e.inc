void run(int mode) {
    int n = 48000, high = mode == 1 ? LLONG_MAX : 1000000000000000000LL;
    int center = 1000000000000000000LL;
    vector<array<int, 3>> events(n);
    for (int i = 0; i < n; ++i) {
        int a = 1LL << (rng() % 60), b = 1LL << (rng() % 60);
        auto& [x, l, r] = events[i];
        if (mode == 0) {
            x = i % 3 ? high : high - a + 1;
            l = high - b + 1;
            r = high;
        } else if (mode == 1) {
            x = i % 3 ? center : center + a;
            l = center;
            r = center + b;
        } else {
            x = i & 1 ? a : high - a + 1;
            l = i % 3 ? b : LLONG_MIN;
            r = i % 5 ? high - b : LLONG_MAX;
            if (!(i % 13)) swap(l, r);
        }
    }
    watch.start();
    FrequencyForest<true> f(high, false);
    vector<int> roots(n + 1);
    for (int i = 0; i < n; ++i) {
        auto [x, l, r] = events[i];
        int p = f.add(roots[i], x);
        if (!(i % 16)) {
            auto [a, b] = f.split(p, l, r);
            consume(f.total(a));
            consume(f.total(b));
            p = f.merge(a, b);
        }
        roots[i + 1] = p;
    }
    watch.split();
    for (int i = 0; i < n; ++i) {
        auto [x, l, r] = events[i];
        consume(f.query(roots[i], l, r));
#if BASELINE
        consume(f.largest_mode(roots[i]));
#else
        consume(f.mode_key(roots[i]));
#endif
    }
    watch.stop();
}
