void run(int mode) {
    int n = mode == 1 ? 1000003 : 100000, q = mode == 0 ? 100000 : 200000;
    vector<int> a(n + 1);
    for (int& x : a) x = mode == 2 ? 0 : rng() % 1000000;
    vector<array<int, 4>> op(q);
    for (int i = 0; i < q; ++i) {
        auto& [id, l, r, v] = op[i];
        l = rng() % n + 1;
        r = rng() % n + 1;
        if (l > r) swap(l, r);
        id = i % 5;
        v = rng() % 1000;
        if (mode == 2) {
            if (id == 0) l = 1, r = n, v = 0;
            if (id == 1) v = 0;
            if (id == 4) v = i & 1 ? -1 : 0;
        } else if (id == 4) {
            v *= (r - l + 1) * (q / 80);
        }
    }
    watch.start();
    RangeAddTree t(a);
    watch.split();
    for (auto [id, l, r, v] : op) {
        if (id == 0)
            t.add(l, r, v);
        else if (id == 1)
            t.set(l, v);
        else if (id == 2)
            consume(t.sum(l, r));
        else if (id == 3)
            consume(t.maximum(l, r));
        else
            consume(t.max_right(l, r, v));
    }
}
