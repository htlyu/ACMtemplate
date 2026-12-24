void run(int mode) {
    int n = 2000, m = 2200;
    int h = mode == 0 ? 3 : mode == 1 ? 1000 : 1999;
    vector<vector<int>> a(n + 1, vector<int>(m + 1));
    for (auto& row : a)
        for (int& x : row) x = (int)rng();
    watch.start();
    auto b = window_extreme_2d(a, h, 11);
    watch.stop();
    consume(b);
}
