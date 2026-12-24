void run(int mode) {
    int n = mode == 1 ? LLONG_MAX : 1000000000;
    int q = 120000;
    vector<array<int, 3>> op(q);
    for (int i = 0; i < q; ++i) {
        auto& [l, r, v] = op[i];
        l = 1 + rng() % n;
        r = 1 + rng() % n;
        if (l > r) swap(l, r);
        v = -1;
        if (i % 4) {
            r = mode == 2 ? min(n, l + 999) : l;
            v = 0;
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
