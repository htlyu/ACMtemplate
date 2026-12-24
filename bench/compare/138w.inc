void run(int mode) {
    int n = mode == 0   ? 70000
            : mode == 1 ? 105000
                        : 250000,
        k = mode == 0   ? 210
            : mode == 1 ? 350
                        : 128;
    vector<vector<int>> g(n + 1);
    vector<int> w(n + 1);
    for (int i = 1; i <= n; i++) {
        w[i] = (int)(rng() % 2000001) - 1000000;
        if (i == 1) continue;
        int p = mode == 0 ? (i - 2) / 23 + 1 : mode == 1 ? 1 : min(i - 1, k / 2);
        g[i].push_back(p);
        g[p].push_back(i);
    }
    watch.start();
    auto ans = tree_knapsack(g, w, k);
    watch.stop();
    consume(ans);
}
