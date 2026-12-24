void run(int mode) {
    int n = mode == 1 ? 2000003 : mode ? 1LL << 20 : 200003;
    int q = mode == 1 ? 650000 : mode ? 500000 : 350000;
    vector<array<int, 4>> ops(q);
    for (auto& [t, l, r, v] : ops) {
        t = rng() % 10;
        l = rng() % n + 1;
        r = rng() % n + 1;
        if (mode == 2)
            r = l;
        else if (l > r)
            swap(l, r);
        v = (int)(rng() % 2001) - 1000;
    }
    watch.start();
    RangeFenwick f(n);
    watch.split();
    for (auto [t, l, r, v] : ops) {
        if (t < 5)
            f.add(l, r, v);
        else if (t < 9 || mode == 2)
            consume(f.sum(l, r));
        else
            consume(f.sum(r));
    }
    consume(f.sum(n));
}
