void run(int mode) {
    int n = 525010;
    vector<vector<int>> g(n + 1);
    vector<u64> a(n + 1);
    for (int i = 1; i <= n; i++) {
        a[i] = mode == 2 ? 1 : rng() % 525010 + 1;
        if (i > 1) g[mode == 2 ? i - 1 : mode ? 1 : rng() % (i - 1) + 1].push_back(i);
    }
    watch.start();
#if BASELINE
    consume(subtree_distance_xor<21>(Hld(g), a));
#else
    vector<int> p(n + 1);
    for (int u = 1; u <= n; ++u)
        for (int v : g[u]) p[v] = u;
    consume(subtree_distance_xor<21>(p, a));
#endif
}
