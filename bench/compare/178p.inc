void run(int mode) {
    int h = 800, n = 3 * h;
    vector<vector<int>> g(n + 1);
    if (mode < 2) {
        if (mode == 1) g[1].push_back(2);
        for (int i = mode == 0 ? 1 : 3; i <= 2 * h; i++) {
            int k = i <= h ? h : 2 * h;
            for (int j = k + 1; j <= k + h; j++)
                if (mode == 0 ? j - i != h : rng() % 7 != 0) g[i].push_back(j);
        }
    } else {
        for (int i = 1; i <= h; i++) {
            for (int j = 1; j <= h; j++) {
                if (j == 1 || j == h || (j != h - 1 && j % 3 == i % 3))
                    g[h + i].push_back(j);
                if (j != i) g[2 * h + i].push_back(h + j);
            }
        }
    }
    watch.start();
    auto reach = bitset_closure<2400>(g);
    watch.stop();
    for (auto& row : reach) consume(hash<bitset<2401>>{}(row));
}
