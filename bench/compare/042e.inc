void run(int mode) {
    int n = mode == 1 ? 230000 : 75000, q = mode == 1 ? 250000 : 110000;
    vector<int> p(n + 1);
    for (int i = 2; i <= n; ++i)
        p[i] = mode == 2 ? i - 1 : mode == 1 ? i / 2 : 1 + rng() % (i - 1);
    vector<pair<int, int>> ops(q);
    for (int i = 0; i < q; ++i) {
        int x = mode == 2 ? 2 + i % (n - 1) : 2 + rng() % (n - 1);
        ops[i] = {x, p[x]};
        if (i & 1) swap(ops[i].first, ops[i].second);
    }
    watch.start();
    LinkCutTree t(n);
    for (int i = 2; i <= n; ++i) consume(t.link(i, p[i]));
    watch.split();
    for (auto [x, y] : ops) consume(t.edge_product(x, y));
}
