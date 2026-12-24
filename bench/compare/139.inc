void run(int mode) {
    int n = mode == 0 ? 160000 : mode == 1 ? 350000 : 480000;
    vector<vector<int>> g(n + 1);
    vector<int> w;
    if (mode != 2) {
        w.resize(n + 1);
        for (auto& x : w) x = (int)rng();
    }
    for (int i = 2; i <= n; i++) {
        int p = mode == 2 ? i - 1 : 1 + rng() % (i - 1);
        g[i].push_back(p);
        g[p].push_back(i);
    }
    watch.start();
    auto a = reroot_distances(g, w);
    watch.stop();
    consume(a);
}
