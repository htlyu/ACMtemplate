void run(int mode) {
    int n = mode == 1 ? 300000 : 100000, q = mode == 1 ? 150000 : 80000;
    vector<int> a(n + 1);
    for (auto& x : a) x = (int)(rng() % 100000) - 50000;
    vector<array<int, 4>> ops(q);
    for (int i = 0, len = n; i < q; ++i) {
        auto& [op, l, r, x] = ops[i];
        op = mode == 2 ? i % 4 : i % 8;
        l = rng() % len + 1;
        r = rng() % len + 1;
        if (l > r) swap(l, r);
        if (mode == 2) l = 1, r = len;
        x = (int)(rng() % 100001) - 50000;
        if (op == 4) ++len;
        if (op == 5) --len;
    }
    watch.start();
    SequenceTreap<> t(a, 0, 41133);
    watch.split();
    for (auto [op, l, r, x] : ops) {
        if (op == 0) t.add(l, r, x);
        if (op == 1) t.reverse(l, r);
        if (op == 2) consume(t.maximum(l, r));
        if (op == 3) consume(t.weighted_sum(l, r));
        if (op == 4) consume(t.insert(l, x));
        if (op == 5) t.erase(r);
        if (op == 6) t.set(l, x);
        if (op == 7) consume(t.at(l)), consume(t.position(r));
    }
}
