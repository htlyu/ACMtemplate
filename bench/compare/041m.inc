void run(int mode) {
    int n = mode == 1 ? 70000 : 45000, q = 8000;
    vector<int> a(n + 1);
    for (auto& x : a) x = (int)rng();
    vector<array<int, 4>> ops(q);
    for (int i = 0; i < q; ++i) {
        auto& [op, l, r, v] = ops[i];
        op = mode == 2 ? i % 16 : i % 2;
        l = 1 + rng() % n;
        r = 1 + rng() % n;
        if (l > r) swap(l, r);
        v = (int)rng();
    }
    watch.start();
    SequenceTreap<10> t(a, mode == 1 ? LLONG_MAX : 1000000007, 41133);
    watch.split();
    for (auto [op, l, r, v] : ops) {
        if (op)
            t.set(l, v);
        else
            consume(t.weighted_sum(l, r, 10));
    }
    consume(t.weighted_sum(1, n, 4));
}
