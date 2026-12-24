void run(int mode) {
    int n = mode == 0 ? 2200 : 100000, k = mode == 0 ? 2100 : mode == 1 ? 2 : 20;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; i++)
        a[i] = mode == 0 ? 1 : mode == 1 ? int64_t(rng()) : i % 50;
    watch.start();
    auto v = min_equal_pairs(a, k);
    watch.stop();
    consume(v);
}
