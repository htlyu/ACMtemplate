void run(int mode) {
    int n = mode == 0 ? 50000 : 200000;
    vector<int> a(n + 1);
    vector<pair<int, int>> e;
    for (int i = 1; i <= n; ++i) {
        a[i] = mode == 2 ? 1 + i % 2 : 1 + rng() % (mode == 1 ? n : 257);
        if (i > 1) e.emplace_back(i, mode == 2 ? i - 1 : 1 + rng() % (i - 1));
    }
    watch.start();
    consume(color_path_counts(a, e));
}
