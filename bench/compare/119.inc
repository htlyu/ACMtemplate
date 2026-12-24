void run(int mode) {
    int n = mode ? 525010 : 100000;
    vector<vector<int>> g(n + 1);
    vector<u64> a(n + 1);
    for (int v = 1; v <= n; ++v) {
        a[v] = mode == 2 ? 1 : mode ? rng() % 525010 + 1 : (unsigned)rng();
        if (v > 1) g[mode == 2 ? v - 1 : rng() % (v - 1) + 1].push_back(v);
    }
    watch.start();

    Hld h(g);
    watch.split();
#if BASELINE
    auto& tree = h;
#else
    auto& tree = h.parent;
#endif
    if (mode)
        consume(subtree_distance_xor<21>(tree, a));
    else
        consume(subtree_distance_xor<32>(tree, a));
}
