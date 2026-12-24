void run(int mode) {
    int n = mode == 1 ? 500000 : 120000, q = mode == 1 ? 320000 : 125000;
    vector<int> a(n + 1, 1);
    vector<array<int, 2>> ops(q);
    for (int i = 0; i < q; ++i) {
        auto& [x, p] = ops[i];
        x = 1 + rng() % n;
        if (i % 8) p = 1 + rng() % (mode == 1 ? 5 : mode ? 2 : 500);
        if (mode == 2) x = i % 8 ? n / 2 + rng() % 100 : 1;
    }
    watch.start();
    JumpForest t(a);
    watch.split();
    for (auto [x, p] : ops)
        if (p)
            t.set(x, p);
        else
            consume(t.jumps(x));
}
