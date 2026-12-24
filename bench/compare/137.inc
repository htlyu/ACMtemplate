void run(int mode) {
    int n = mode == 1 ? 55000 : 37000, m = mode == 1 ? 88 : 164;
    vector<array<int, 3>> items(m);
    for (auto& [v, w, c] : items) {
        v = 1 + rng() % (mode == 1 ? 23 : 173);
        w = (int)(rng() % 4001) - 1250;
        c = mode == 0   ? 1 + rng() % 37
            : mode == 1 ? 50 + rng() % 1900
            : rng() % 5 ? 1 + rng() % 3
                        : LLONG_MAX;
    }
    vector<int> dp(n + 1, mode == 2 ? LLONG_MIN : 0);
    dp[0] = 0;
    watch.start();
    for (auto [v, w, c] : items) knapsack_bounded(dp, v, w, c);
    watch.stop();
    consume(dp);
}
