void run(int mode) {
    int n = mode == 1 ? 2000000 : mode ? 1 : 500000;
    int m = mode == 1 ? 1 : mode ? 2000000 : 3;
    int q = mode == 2 ? 160000 : 260000;
    vector<array<int, 6>> ops(q);
    for (auto& [t, a, b, c, d, v] : ops) {
        t = rng() % 10;
        a = rng() % n + 1;
        c = rng() % n + 1;
        b = rng() % m + 1;
        d = rng() % m + 1;
        if (mode == 2) c = a, d = b;
        if (t >= 5) {
            if (a > c) swap(a, c);
            if (b > d) swap(b, d);
        }
        v = (int)(rng() % 2001) - 1000;
    }
    watch.start();
    Fenwick2D f(n, m);
    watch.split();
    for (auto [t, a, b, c, d, v] : ops) {
        if (t < 5)
            f.add(a, b, v);
        else if (t < 9 || mode == 2)
            consume(f.sum(a, b, c, d));
        else
            consume(f.sum(c, d));
    }
    consume(f.sum(n, m));
}
