void run(int mode) {
    int n = mode == 2 ? 3400 : 2400;
    vector<vector<int>> g(n + 1);
    if (mode == 0) {
        for (int i = 1; i <= n; i++)
            for (int j = n; j > i; j--) g[i].push_back(j);
    } else if (mode == 1) {
        for (int i = 1; i <= n / 2; i++)
            for (int j = n / 2 + 1; j <= n; j++) g[i].push_back(j);
    } else {
        for (int i = n; i > 1; i--) g[i].push_back(i - 1);
    }
    watch.start();
    auto reach = bitset_closure<3456>(g);
    watch.stop();
    for (auto& row : reach) consume(hash<bitset<3457>>{}(row));
}
