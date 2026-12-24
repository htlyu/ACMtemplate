void run(int mode) {
    int n = mode == 1 ? 3200 : 2400;
    vector<vector<int>> g(n + 1);
    for (int i = 1; i <= n; i++) {
        if (mode == 2) g[i].push_back(((i - 1) ^ 1) + 1);
        for (int j = n; j > (mode == 2 ? i + (i & 1) : i); j--)
            if ((mode == 1 && j == i + 1) || (rng() & 1)) g[i].push_back(j);
        if (mode) ranges::shuffle(g[i], mt19937_64(rng()));
    }
    watch.start();
    auto reach = bitset_closure<3200>(g);
    watch.stop();
    for (auto& row : reach) consume(hash<bitset<3201>>{}(row));
}
