void run(int mode) {
    int C = 1024, n = 7;
    vector<pair<int, int>> a(n + 1);
    a[3] = {C, 2}, a[4] = {C, 3}, a[5] = {C / 2, 2};
    vector<array<int, 3>> queries(30000, {4, 5, C});
    if (mode == 1) {
        a[3] = {C / 2, 3};
        a[4] = {C, 2};
        a[5] = {C, 7};
        ranges::fill(queries, array<int, 3>{3, 4, C});
    }
    if (mode == 2) {
        a[3] = {0, 7}, a[4] = {1, 3}, a[5] = {C, 1};
        for (auto& [l, r, c] : queries) l = 3, r = 5, c = rng() % C;
    }
    queries.push_back({3, 5, C});
    queries.push_back({4, 6, 0});
    watch.start();
    auto v = range_knapsack(a, queries);
    watch.stop();
    consume(v);
}
