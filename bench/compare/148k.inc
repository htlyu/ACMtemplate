void run(int mode) {
    int n = mode == 0 ? 2100 : mode == 1 ? 4000 : 3300;
    int k = mode == 0 ? 300 : mode == 1 ? 1450 : 810;
    vector<int> a(n + 1);
    int value = 0;
    for (int i = 1; i <= n; ++i) {
        if (!mode)
            a[i] = rng() % 9;
        else if (mode == 1)
            a[i] = (i - 1) / 2;
        else {
            if (rng() % 6 == 0) value = int64_t(rng());
            a[i] = value;
        }
    }
    watch.start();
    auto ans = min_equal_pairs(a, k);
    watch.stop();
    consume(ans);
}
