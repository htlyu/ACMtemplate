void run(int mode) {
    int n = mode == 2 ? 200000 : 170000;
    vector<int> a(n + 1);
    vector<pair<int, int>> e;
    for (int i = 1; i <= n; ++i) {
        a[i] = mode == 0 ? 1 : mode == 1 ? i : 1 + rng() % 5;
        if (i > 1)
            e.emplace_back(i, mode == 0 ? 1 : mode == 1 ? i / 2 : 1 + rng() % (i - 1));
    }
    if (mode) shuffle(e.begin(), e.end(), rng);
    watch.start();
    consume(color_path_counts(a, e));
}