void run(int mode) {
    int n = 250000;
    vector<vector<int>> g(n + 1);
    for (int i = 2; i <= n; i++) {
        int p = mode == 2 ? i - 1 : mode ? i / 2 : 1 + rng() % (i - 1);
        g[i].push_back(p);
        g[p].push_back(i);
    }
    Hld h(g);
    vector<int> cost(n + 1, LLONG_MAX);
    for (int i = 2; i <= n; i++)
        cost[i] = min<int>(cost[h.parent[i]], 1 + rng() % 100000);
    int q = mode == 2 ? 2 : mode ? 4 : 10000, k = mode == 2 ? n - 1 : mode ? n / 2 : 30;
    vector<vector<int>> queries(q, vector<int>(k));
    for (auto& a : queries) {
        if (mode) {
            iota(a.begin(), a.end(), n - k + 1);
            shuffle(a.begin(), a.end(), rng);
        } else
            for (int& v : a) v = 2 + rng() % (n - 1);
    }
    watch.start();
    for (auto& a : queries) consume(virtual_cut(h, cost, a));
}
