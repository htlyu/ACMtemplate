void run(int mode) {
    int n = 2304, block = mode == 0 ? 768 : mode == 1 ? 384 : 512;
    vector<vector<int>> g(n + 1);
    for (int i = 1; i <= n; i++) {
        if (mode != 1) g[i].push_back(i);
        if (mode == 1) g[i].push_back(((i - 1) ^ 1) + 1);
        int next = ((i - 1) / block + 1) * block;
        for (int j = next + 1; j <= min(n, next + block); j++)
            if (mode != 2 || rng() % 7) g[i].push_back(j);
        if (mode == 2) ranges::shuffle(g[i], mt19937_64(rng()));
    }
    watch.start();
    auto reach = bitset_closure<2304>(g);
    watch.stop();
    for (auto& row : reach) consume(hash<bitset<2305>>{}(row));
}
