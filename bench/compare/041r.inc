void run(int mode) {
    int n = mode == 0 ? 100000 : 250000, q = mode == 0 ? 180000 : 300000;
    vector<int> a(n + 1);
    iota(a.begin(), a.end(), 0LL);
    vector<array<int, 3>> ops(q);
    for (int i = 0; i < q; ++i) {
        auto& [l, r, id] = ops[i];
        id = mode == 2 ? i % n + 1 : (int)(rng() % n) + 1;
        if (i % 23 == 0) l = gcd(id, n), r = id;
        if (mode == 1 && l) r = n;
    }
    watch.start();
    SequenceTreap<> t(a, 0, 41133);
    watch.split();
    for (auto [l, r, id] : ops) {
        if (l) t.reverse(l, r);
        consume(t.position(id));
    }
}
