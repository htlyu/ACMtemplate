void run(int mode) {
    int n = mode == 0 ? 100000 : mode == 1 ? 280000 : 320000;
    vector<array<int, 2>> e;
    for (int i = 2; i <= n; ++i) {
        int p = mode == 2 ? i - 1 : rng() % (i - 1) + 1;
        e.push_back({p, i});
        if (mode == 0 && i % 4 == 0) e.push_back({i, p});
    }
    if (mode != 2) {
        int m = mode == 0 ? 175000 : 700000;
        while (ssize(e) < m)
            e.push_back({int64_t(rng() % n + 1), int64_t(rng() % n + 1)});
        shuffle(e.begin(), e.end(), rng);
    }
    watch.start();
    Lowlink low(n, e);
    watch.split();
    auto g = low.block_tree(true);
    watch.stop();
    consume(low.count);
    consume(low.component);
    consume(low.roots);
    consume(low.cut);
    consume(low.bridge);
    consume(low.orientation);
    consume(low.blocks);
    consume(g);
}
