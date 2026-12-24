void run(int mode) {
    int n = 49000;
    vector<array<int, 5>> p(n);
    for (int i = 0; i < n; ++i) {
        if (mode == 0) p[i] = {i, i, i, i, 100};
        if (mode == 1) p[i] = {i, n - i, (int)rng(), (int)rng(), (int)(rng() % 1000) + 1};
        if (mode == 2)
            p[i] = {(int)rng(), (int)rng(), (int)rng(), (int)rng(), -(int)(rng() % 1000)};
    }
    ranges::shuffle(p, rng);
    watch.start();
    consume((i128)dominance_chain(p).value());
}
