void run(int mode) {
    int n = mode == 0 ? 15 : 17;
    vector<vector<int>> tables(mode == 0 ? 4 : 1, vector<int>(1LL << n));
    for (auto& a : tables)
        for (int j = 1; j < (1LL << n); j++)
            a[j] = mode == 0   ? (int)(rng() % 2000001) - 1000000
                   : mode == 1 ? 1 + rng() % 1000000
                               : 1 + int64_t(rng() % 1000) + 500 * popcount((u64)j);
    vector<i128> ans;
    for (auto& a : tables)
        if (mode != 2) a[5] = mode ? LLONG_MAX : LLONG_MIN;
    watch.start();
    for (auto& a : tables) ans.push_back(min_partition_cost(a));
    watch.stop();
    consume(ans);
}
