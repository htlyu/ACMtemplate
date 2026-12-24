void run(int mode) {
    int n = mode == 1 ? 250000 : 80000, m = mode == 1 ? 10 : 36;
    vector<vector<pair<int, int>>> groups(m);
    for (auto& a : groups)
        for (int i = 0; i < (mode == 0 ? 20 : 16); i++) {
            int v = mode == 2 ? rng() % (n * 2) : 1 + rng() % 500;
            if (mode == 0 && i == 0) v = 1;
            if (mode == 1 && i % 5 == 2) v = 0;
            a.emplace_back(v, int64_t(rng() % 101) - 45);
        }
    vector<int> f(n + 1, mode ? LLONG_MIN : 0);
    f[0] = 0;
    watch.start();
    for (auto& a : groups) knapsack_group(f, a);
    watch.stop();
    consume(f);
}