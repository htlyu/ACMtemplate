void run(int mode) {
    int n = mode == 0 ? 55000 : 100000, k = mode == 0 ? 10 : 20;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; i++)
        a[i] = mode == 0 ? rng() % 7000 + 1 : mode == 1 ? rng() % 83 + 1 : 1;
    watch.start();
    auto v = min_equal_pairs(a, k);
    watch.stop();
    consume(v);
}
