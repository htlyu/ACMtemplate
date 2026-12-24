void run(int mode) {
    int n = mode == 0 ? 1000000000 : LLONG_MAX;
    int q = mode == 0 ? 300000 : 100000;
    vector<array<int, 3>> op(q);
    for (int i = 0; i < q; ++i) {
        auto& [l, r, v] = op[i];
        l = 1 + rng() % n;
        r = 1 + rng() % n;
        if (l > r) swap(l, r);
        v = rng() & 1;
        if (mode == 1 && i % 3 == 2) v = -1;
        if (mode == 2) {
            if (i % 3 == 0) r = l, v = 0;
            if (i % 3 == 1) v = -1;
            if (i % 3 == 2) l = 1, r = n, v = 1;
        }
    }
    watch.start();
    BinaryAssignTree t(n);
    watch.split();
    for (auto [l, r, v] : op) {
        if (v == -1)
            consume(t.sum(l, r));
        else {
            t.assign(l, r, v);
            consume(t.total());
        }
    }
}
