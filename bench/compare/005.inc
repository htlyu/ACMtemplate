void run(int mode) {
    int n = mode == 1 ? 1800 : 768, m = mode == 1 ? 1600 : 768;
    int len = mode == 1 ? 2000000 : 700000;
    vector<int> a(len + 1);
    for (int i = 1; i <= len; ++i) a[i] = mode == 2 ? i : (int)rng();
    vector<vector<int>> grid(n + 1, vector<int>(m + 1));
    for (auto& row : grid)
        for (int& v : row) v = mode == 2 ? LLONG_MAX : (int)rng();
    watch.start();
    consume(window_extreme(a, mode == 2 ? len : 253));
    consume(window_extreme_2d(grid, mode == 2 ? n : 97, mode == 2 ? 1 : 37, false));
}
