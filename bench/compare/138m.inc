void run(int mode) {
    int n = mode == 0 ? 7001 : mode == 1 ? 11001 : 95001;
    int k = mode == 2 ? 480 : n;
    vector<vector<int>> g(n + 1);
    vector<int> w(n + 1);
    for (int i = 1; i <= n; i++) {
        w[i] = (int)(rng() % 2000001) - 1000000;
        if (i == 1) continue;
        int p = mode == 0 ? i - 1 : mode == 1 ? (i % 2 == 0 ? i - 1 : i - 2) : i / 2;
        g[i].push_back(p);
        g[p].push_back(i);
    }
    watch.start();
    auto ans = tree_knapsack(g, w, k, mode == 0 ? n / 2 + 1 : 1);
    watch.stop();
    consume(ans);
}
