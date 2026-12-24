void run(int mode) {
    int n = mode == 0 ? 100000 : 200000;
    int l = mode == 2 ? LLONG_MIN : 1, r = mode == 2 ? LLONG_MAX : mode == 1 ? n : 50000;
    vector<RealLine> lines(n);
    vector<int> q(n);
    for (int i = 1; i <= n; ++i) {
        if (mode == 0)
            lines[i - 1] = {1 + (rng() % 390) / 4.0L,
                            ((int)(rng() % 800000) - 400000) / 4.0L};
        if (mode == 1) lines[i - 1] = {2.0L * i, -1.0L * i * i};
        if (mode == 2) lines[i - 1] = {0, 7};
        q[i - 1] = mode == 2 ? (int)rng() : 1 + rng() % r;
    }
    if (mode == 1) shuffle(lines.begin(), lines.end(), rng);
    watch.start();
    LiChao<> t(l, r, mode == 0);
    for (auto f : lines) t.add(f);
    watch.split();
    for (int x : q) {
        int id = t.query(x);
        consume(id);
        consume((int)(t.value(id, x) * 4));
    }
}
