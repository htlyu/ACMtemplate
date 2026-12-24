void run(int mode) {
    int n = mode == 1 ? 100001 : 65001, k = mode == 1 ? 360 : 190;
    vector<vector<int>> g(n + 1);
    vector<int> w(n + 1);
    for (int i = 1; i <= n; i++) {
        w[i] = int64_t(rng() % 2000001) - 1000000;
        if (i == 1) continue;
        int p = mode == 0   ? ((i - 2) % 3 == 2 ? i - 1 : 1)
                : mode == 1 ? (i == n ? i - 1 : 1)
                            : min<int>(i - 1, 1 + int64_t(rng() % 80));
        g[p].push_back(i);
        g[i].push_back(p);
    }
    watch.start();
    auto ans = tree_knapsack(g, w, k);
    watch.stop();
    consume(ans);
}