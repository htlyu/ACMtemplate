void run(int mode) {
    int n = mode == 1 ? 500000 : 200000, q = mode == 1 ? 240000 : 200000;
    vector<int> a(n + 1);
    for (auto& v : a) v = (int)rng();
    vector<array<int, 3>> ops(q);
    for (int i = 0; i < q; ++i) {
        auto& [l, r, x] = ops[i];
        l = rng() % n + 1;
        r = rng() % n + 1;
        if (l > r) swap(l, r);
        x = rng() % n + 1;
        if (mode == 2) x = i + 1;
        if (mode == 1) r = min(n, l + (int)(rng() % 101));
    }
    watch.start();
    SplaySequence t(a);
    watch.split();
    for (auto [l, r, x] : ops) {
        if (mode != 2) t.reverse(l, r);
        consume(t.at(x));
    }
    auto b = t.values();
    watch.stop();
    consume(b);
}
