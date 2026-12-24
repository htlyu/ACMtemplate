void run(int mode) {
    int n = mode == 1 ? 300000 : 100000, q = mode == 1 ? 150000 : 100000;
    vector<int> a(n + 1);
    iota(a.begin(), a.end(), 0LL);
    vector<array<int, 2>> ops(q);
    for (int i = 0; i < q; ++i) {
        auto& [l, r] = ops[i];
        l = rng() % n + 1;
        r = rng() % n + 1;
        if (l > r) swap(l, r);
        if (mode == 2) l = i % 2 ? 1 : 1 + i / 2, r = i % 2 ? n - i / 2 : n;
    }
    watch.start();
    SplaySequence t(a);
    watch.split();
    for (auto [l, r] : ops) t.reverse(l, r);
    auto b = t.values();
    watch.stop();
    consume(b);
}
