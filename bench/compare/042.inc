void run(int mode) {
    int n = mode == 1 ? 125000 : 35000, q = mode == 1 ? 95000 : 40000, h = n / 2;
    vector<int> p(n + 1), a(n + 1);
    for (int i = 2; i <= n; ++i) p[i] = mode == 2 ? i - 1 : rng() % min(h, i - 1) + 1;
    for (int& z : a) z = (int)(rng() % 2000001) - 1000000;
    vector<array<int, 4>> ops(q);
    for (int i = 0; i < q; ++i) {
        auto& [op, x, y, z] = ops[i];
        op = i % 8;
        x = rng() % n + 1;
        y = rng() % n + 1;
        z = (int)(rng() % 201) - 100;
        if (mode == 2) {
            if (op <= 1) x = 1, y = n;
            if (op == 3) x = n, y = n - 1;
        }
        if (op == 3 && mode != 2) x = h + 1 + rng() % h, y = 1 + rng() % h;
        if (op == 4) x = 2 + rng() % (n - 1);
    }
    watch.start();
    LinkCutTree t(a);
    for (int i = 2; i <= n; ++i) t.link(i, p[i]);
    watch.split();
    for (auto [op, x, y, z] : ops) {
        if (op == 0) {
#if BASELINE
            consume(*t.path_sum(x, y));
#else
            consume(*t.query(x, y));
#endif
        }
        if (op == 1) consume(t.path_add(x, y, z));
        if (op == 2) consume(t.path_size(x, y));
        if (op == 3) {
            consume(t.cut(x, p[x]));
            consume(t.link(x, p[x] = y));
        }
        if (op == 4) consume(*t.edge_product(x, p[x]));
        if (op == 5) consume(t.connected(x, y));
        if (op == 6) t.set(x, z);
        if (op == 7) consume(t.get(x));
    }
}
