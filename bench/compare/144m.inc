void run(int mode) {
    int n = mode == 0 ? 160000 : mode == 1 ? 400000 : 500000;
    vector<int> x(n), k(n);
    vector<i128> y(n);
    for (int i = 0; i < n; i++) {
        x[i] = mode == 2 ? i / 4 : i;
        y[i] = mode == 0   ? i128(i) * i + rng() % 150
               : mode == 1 ? i128(i) * i
                           : i128(i) + int64_t(rng() % 3);
        k[i] = mode == 2 ? int64_t(rng() % 24) - 12 : int64_t(rng() % (2 * n));
    }
    ranges::sort(k);
    watch.start();
    LowerHull h;
    for (int i = 0; i < n; i++) h.add(x[i], y[i]);
    watch.split();
    for (int v : k) consume(h.query_increasing(v));
    watch.stop();
}
