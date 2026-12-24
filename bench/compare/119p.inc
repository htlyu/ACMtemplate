void run(int mode) {
    int n = 525010;
    vector<int> p(n + 1);
    vector<u64> a(n + 1);
    for (int i = 1; i <= n; i++) {
        a[i] = mode == 2 ? 1 : rng() % 525010 + 1;
        if (i > 1) p[i] = mode == 2 ? i - 1 : mode ? 1 : rng() % (i - 1) + 1;
    }
    watch.start();
#if BASELINE
    vector<vector<int>> g(n + 1);
    for (int u = 2; u <= n; u++) g[p[u]].push_back(u);
    consume(subtree_distance_xor<21>(Hld(g), a));
#else
    consume(subtree_distance_xor<21>(p, a));
#endif
}
