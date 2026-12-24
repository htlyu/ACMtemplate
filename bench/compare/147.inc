void run(int mode) {
    int n = mode == 0 ? 340000 : mode == 1 ? 900000 : 1200000;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; i++) a[i] = a[i - 1] + (mode == 2 ? 0 : rng() % 10);
    int target = mode == 0 ? 81 : mode == 1 ? 5000 : 0;
    watch.start();
    auto p = monotone_dp(n, [&](int j, int i) {
        int d = a[i] - a[j] - target;
        return d * d;
    });
    watch.stop();
    consume(p);
}
