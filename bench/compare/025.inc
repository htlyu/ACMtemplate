void run(int mode) {
    int n = mode == 0 ? 100000 : mode == 1 ? 750000 : 262144;
    vector<pair<int, int>> e;
    if (mode < 2) {
        e.resize(2 * n);
        for (auto& [x, y] : e) {
            x = 1 + rng() % n;
            y = 1 + rng() % n;
        }
    } else {
        for (int k = 1; k < n; k *= 2)
            for (int i = 1; i <= n; i += k * 2) e.emplace_back(i, i + k);
    }
    watch.start();
    RollbackDsu d(n);
    watch.split();
    int t = d.snapshot();
    for (auto [x, y] : e) consume(d.unite(x, y));
    consume(d.pairs);
    for (auto [x, y] : e) {
        consume(d.same(x, y));
        consume(d.size(mode == 2 ? n : x));
    }
    d.rollback(t);
    consume(d.pairs);
    for (int l = 0; l < ssize(e); l += 2048) {
        int s = d.snapshot();
        for (int i = l; i < min<int>(l + 2048, ssize(e)); ++i) {
            auto [x, y] = e[i];
            consume(d.unite(x, y));
        }
        consume(d.pairs);
        d.rollback(s);
    }
    consume(d.pairs);
}
