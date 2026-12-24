void run(int mode) {
    int n = mode == 0 ? 1800 : mode == 1 ? 2700 : 3800;
    vector<vector<int>> g(n + 1);
    if (mode == 0) {
        for (int e = 0; e < 8000; e++) g[1 + rng() % n].push_back(1 + rng() % n);
    } else if (mode == 1) {
        for (int i = 1; i <= n; i++)
            for (int j = 1; j <= n; j++)
                if (rng() % 8 == 0) g[i].push_back(j);
    } else
        for (int i = 1; i < n; i++) g[i].push_back(i + 1);
    watch.start();
    auto reach = bitset_closure<3840>(g);
    watch.stop();
    for (auto& row : reach) consume(hash<bitset<3841>>{}(row));
}
