void run(int mode) {
    int n = 620000;
    vector<pair<int, int>> a(n);
    for (int i = 0; i < n; ++i) {
        int l = mode == 0 ? i : mode == 1 ? n - i : 17;
        a[i] = {l, l + (mode == 2 ? int64_t(rng() % n) : 0)};
    }
    watch.start();
    auto b = merge_intervals(move(a));
    watch.stop();
    consume(b);
}
