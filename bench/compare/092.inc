void run(int mode) {
    int n = mode == 0 ? 30000 : mode == 1 ? 100000 : 150000;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; ++i) a[i] = i & 1 ? i : -i;
    vector<pair<int, int>> op;
    for (int i = 1; i <= n; ++i) {
        int l = i, r = mode == 2 ? i : min(n, i + 12344);
        if (!mode) {
            l = 1 + rng() % n;
            r = 1 + rng() % n;
            if (l > r) swap(l, r);
        }
        op.emplace_back(l, r);
    }
    watch.start();
    TwoSat sat(n);
    RangeSat tree(sat, a);
    sat.force(a[1]);
    tree.imply(a[1], 1, n);
    for (int i = 1; i <= n; ++i) {
        auto [l, r] = op[i - 1];
        tree.imply(a[i], l, r);
    }
    watch.split();
    auto value = sat.solve();
    watch.stop();
    assert(value);
    consume(value);
}
