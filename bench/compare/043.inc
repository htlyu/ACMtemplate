void run(int mode) {
    int n = mode == 1 ? 430000 : 180000, q = mode == 1 ? 285000 : 150000;
    vector<int> a(n + 1, 1);
    if (mode != 2)
        for (auto& v : a) v = 1 + rng() % (mode == 1 ? n : 21);
    vector<array<int, 2>> ops(q);
    for (int i = 0; i < q; ++i) {
        auto& [x, p] = ops[i];
        x = 1 + rng() % n;
        if (i % 2)
            p = 1 + rng() % (mode == 2 ? 2 : mode == 1 ? n : 21);
        else if (mode == 2)
            x = 1;
        if (i % 101 == 1) p = LLONG_MAX;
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
