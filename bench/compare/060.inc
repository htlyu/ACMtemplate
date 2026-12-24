void run(int mode) {
    int n = mode == 0   ? 100000
            : mode == 1 ? 500000
                        : 524289,
        q = mode == 1 ? 500000 : 200000;
    vector<vector<int>> g(n + 1);
    for (int i = 2; i <= n; ++i) {
        int p = mode == 2 ? i - 1 : mode == 1 ? i / 2 : 1 + rng() % (i - 1);
        g[i].push_back(p);
        g[p].push_back(i);
    }
    vector<pair<int, int>> query(q);
    for (auto& [u, v] : query) {
        u = 1 + rng() % n;
        v = 1 + rng() % n;
    }
    watch.start();
    Hld h(g);
    watch.split();
    for (int i = 0; i < q; ++i) {
        auto [u, v] = query[i];
        int k = v % (h.depth[u] + 2);
        if (i % 4 == 0) consume(h.lca(u, v));
        if (i % 4 == 1) consume(h.kth_ancestor(u, k));
        if (i % 4 == 2)
            consume(h.highest_ancestor(u, [&](int x) { return h.depth[x] >= k; }));
        if (i % 4 == 3) {
            int len = 0;
            h.path(u, v, [&](int l, int r) { len += r - l + 1; }, i & 4);
            consume(len);
        }
    }
    watch.stop();
    consume(h.in);
    consume(h.out);
    consume(h.rev);
    consume(h.size);
    consume(h.heavy);
}
