void run(int mode) {
    int n = 48000, c = 7LL << 57;
    vector<array<int, 4>> records(n);
    for (int i = 0; i < n; ++i) {
        auto& [p, x, l, r] = records[i];
        p = i;
        int e = rng() % 63, y = rng() % 63;
        if (mode == 0) {
            x = LLONG_MAX - (1LL << (i % 3 ? 0 : e)) + 1;
            l = LLONG_MAX - (1LL << y) + 1;
            r = LLONG_MAX;
        } else if (mode == 1) {
            x = i % 3 ? c : c + (1LL << e);
            if (i % 257 == 0) x = c - 1;
            l = c;
            r = c + (1LL << y);
        } else {
            x = (1LL << e) + (rng() & ((1LL << e) - 1));
            l = (1LL << y) - 1;
            r = rng() & LLONG_MAX;
            if (l > r) swap(l, r);
            if (i % 13 == 0) l = LLONG_MIN;
            if (i % 29 == 0) swap(l, r);
        }
    }
    watch.start();
    FrequencyForest<true> f(LLONG_MAX, false);
    vector<int> roots(n + 1);
    for (int i = 0; i < n; ++i) {
        auto [p, x, l, r] = records[i];
        int u = f.add(roots[p], x);
        if ((i & 15) == 0) {
            auto [a, b] = f.split(u, l, r);
            consume(f.total(a));
            consume(f.total(b));
            u = f.merge(a, b);
        }
        roots[i + 1] = u;
    }
    watch.split();
    for (auto [p, x, l, r] : records) {
        consume(f.query(roots[p], l, r));
#if BASELINE
        consume(f.largest_mode(roots[p]));
#else
        consume(f.mode_key(roots[p]));
#endif
    }
    watch.stop();
}
