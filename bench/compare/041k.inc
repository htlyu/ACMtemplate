void run(int mode) {
    int n = mode == 1 ? 60000 : mode == 0 ? 800 : 30000, q = mode ? 6000 : 12000;
    int mod = mode == 1 ? 1000000007 : mode == 0 ? 0 : LLONG_MAX;
    auto value = [&]() { return mode ? (int)rng() : (int)(rng() % 201) - 100; };
    vector<int> a(n + 1);
    for (auto& x : a) x = value();
    vector<array<int, 5>> ops(q);
    for (int i = 0, len = n; i < q; ++i) {
        auto& [op, l, r, x, k] = ops[i];
        op = i % 8;
        l = rng() % len + 1;
        r = rng() % len + 1;
        if (l > r) swap(l, r);
        x = value();
        k = rng() % 11;
        if (op == 0) ++len;
        if (op == 1) --len;
    }
    watch.start();
    SequenceTreap<10> t(a, mod, 41133);
    watch.split();
    for (auto [op, l, r, x, k] : ops) {
        if (op == 0)
            consume(t.insert(l, x));
        else if (op == 1)
            t.erase(r);
        else if (op == 2 || op == 3)
            t.set(l, x);
        else if (op == 4)
            consume(t.maximum(l, r));
        else
            consume(t.weighted_sum(l, r, k));
    }
}
