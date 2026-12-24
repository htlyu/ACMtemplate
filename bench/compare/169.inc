void run(int mode) {
    int n = mode == 0 ? 320000 : mode == 1 ? 1000000 : 550000;
    vector<pair<int, int>> a(n);
    for (int i = 0; i < n; ++i) {
        int l = mode == 0 ? rng() % (100 * n) : mode == 1 ? 3 * i : rng() % n;
        int r = mode == 0 ? l + rng() % 100 : mode == 1 ? l + 2 : l + 1 + rng() % (2 * n);
        a[i] = {l, r};
    }
    if (mode == 1) shuffle(a.begin(), a.end(), rng);
    watch.start();
    auto b = merge_intervals(move(a));
    watch.stop();
    for (int i = 1; i < ssize(b); ++i) assert(b[i - 1].second < b[i].first);
    consume(b);
}
