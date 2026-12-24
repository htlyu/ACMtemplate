void run(int mode) {
    int n = mode == 0   ? 50000
            : mode == 1 ? 130000
                        : 110000,
        q = mode == 0   ? 55000
            : mode == 1 ? 130000
                        : 150000;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; ++i)
        a[i] = mode == 0    ? (int)(rng() % 2000001) - 1000000
               : mode == 1  ? i
               : i <= n / 2 ? 1
                            : n - i;
    vector<array<int, 2>> queries(q);
    for (auto& [l, r] : queries) {
        l = 1 + rng() % n;
        r = 1 + rng() % n;
        if (mode == 2) r = n;
        if (l > r) swap(l, r);
    }
    watch.start();
    auto b = subarray_minimum_sums(a, queries);
    watch.stop();
    consume(b);
}
