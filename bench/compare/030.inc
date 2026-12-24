void run(int mode) {
    int n = mode == 0 ? 50000 : mode == 1 ? 90000 : 55000;
    int l = mode == 0 ? 1 : mode == 1 ? -1000000000 : LLONG_MIN;
    int r = mode == 0 ? 39989 : mode == 1 ? 1000000000 : LLONG_MAX;
    uniform_int_distribution<int> coord(l, r);
    vector<array<int, 4>> lines(n);
    vector<int> q(n);
    for (int i = 0; i < n; ++i) {
        auto& [x, a, y, b] = lines[i];
        x = coord(rng);
        y = mode == 2 ? x : coord(rng);
        a = (int)(rng() % 1000000000) + 1;
        b = (int)(rng() % 1000000000) + 1;
        if (mode == 1) a = -a;
        q[i] = mode == 2 && i % 2 ? x : coord(rng);
    }
    watch.start();
    LiChaoSegments t(l, r, mode == 1);
    for (auto [x, a, y, b] : lines) t.add(x, a, y, b);
    watch.split();
    for (int x : q) {
        int id = t.query(x);
        consume(id);
        if (id) {
            auto z = t.value(id, x);
            consume(z.num);
            consume(z.den);
        }
    }
}
