void run(int mode) {
    int n = mode == 1 ? 100000 : 50000, m = mode == 1 ? 190 : 110;
    vector<array<int, 2>> items(m);
    vector<vector<pair<int, int>>> groups(m / 5);
    int vlim = mode == 2 ? 2 * n : 111;
    for (auto& [v, w] : items) v = 1 + rng() % vlim, w = (int)(rng() % 101) - 30;
    for (auto& group : groups)
        for (int j = 0; j < 6; ++j) {
            int w = (int)(rng() % 101) - 30;
            group.emplace_back(j ? rng() % vlim : 0, w);
        }
    vector<int> dp(n + 1, mode == 1 ? 0 : LLONG_MIN);
    dp[0] = 0;
    watch.start();
    for (int j = 0; j < m; ++j) {
        auto [v, w] = items[j];
        if (j % 2)
            knapsack_01(dp, v, w);
        else
            knapsack_unbounded(dp, v, w);
    }
    watch.split();
    for (auto& g : groups) knapsack_group(dp, g);
    watch.stop();
    consume(dp);
}
