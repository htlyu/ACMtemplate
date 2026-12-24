void run(int mode) {
    int n = 250000;
    vector<vector<int>> g(n + 1);
    for (int i = 2; i <= n; i++) {
        int p = mode == 2 ? i - 1 : mode ? i / 2 : 1 + rng() % (i - 1);
        g[i].push_back(p);
        g[p].push_back(i);
    }
    Hld h(g);
    int q = mode ? 1 : 10000, k = mode == 2 ? 500000 : mode ? 200000 : 25;
    vector<vector<int>> queries(q, vector<int>(k));
    for (auto& a : queries) {
        if (mode == 1) {
            iota(a.begin(), a.end(), n - k + 1);
            shuffle(a.begin(), a.end(), rng);
        } else
            for (int& v : a) v = 1 + rng() % (mode == 2 ? 32 : n);
    }
    watch.start();
    for (auto& a : queries) {
        VirtualTree t(h, a);
        consume(t.node);
        consume(t.parent);
    }
}
