void run(int mode) {
    int h = 800, n = 3 * h;
    vector<vector<int>> g(n + 1);
    for (int i = 1; i <= h; i++)
        for (int j = h + 1; j <= 2 * h; j++) g[i].push_back(j);
    for (int i = h + 1; i <= 2 * h; i++)
        for (int j = 2 * h + 1; j <= n; j++)
            if (mode == 0 || (mode == 1 ? (i + j) % 2 == 0 : j - i != h))
                g[i].push_back(j);
    watch.start();
    auto reach = bitset_closure<2432>(g);
    watch.stop();
    for (auto& row : reach) consume(hash<bitset<2433>>{}(row));
}
