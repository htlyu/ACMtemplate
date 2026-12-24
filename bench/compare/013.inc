void run(int mode) {
    int n = mode == 1 ? 2000003 : mode ? 1LL << 20 : 200003;
    int q = mode == 1 ? 650000 : mode ? 500000 : 350000;
    vector<array<int, 4>> ops(q);
    int total = 0;
    for (auto& [t, l, r, k] : ops) {
        t = rng() % 5;
        l = rng() % n + 1;
        r = rng() % n + 1;
        if (mode == 2)
            r = l;
        else if (l > r)
            swap(l, r);
        if (t < 2) {
            l = rng() % n + 1;
            k = rng() % 1000001;
            total += k;
        } else if (t == 2)
            k = mode == 2 ? total + (rng() & 1) : rng() % (total + 2);
    }
    watch.start();
    Fenwick f(n);
    watch.split();
    for (auto [t, l, r, k] : ops) {
        if (t < 2)
            f.add(l, k);
        else if (t == 2)
            consume(f.lower_bound(k));
        else if (t == 3 || mode == 2)
            consume(f.sum(l, r));
        else
            consume(f.sum(r));
    }
    consume(f.sum(n));
}
