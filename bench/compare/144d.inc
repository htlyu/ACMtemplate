void run(int mode) {
    int n = mode == 0 ? 250000 : mode == 1 ? 520000 : 680000;
    vector<int> x(n), k(n);
    for (int i = 0; i < n; i++) {
        x[i] = mode == 2 ? rng() % 2 : rng() % 100;
        k[i] = mode == 1 ? int64_t(rng() % (120 * n)) - 20 * n : 0;
    }
    i128 f = 0;
    int s = 0;
    watch.start();
    LowerHull h;
    h.add(0, 0);
    for (int i = 0; i < n; i++) {
        s += x[i];
        i128 t = s - 1000;
        f = mode == 1 ? h.query(k[i]) : h.query_increasing(2 * t);
        f += t * t;
        h.add(s, f + i128(s) * s);
        consume(f);
    }
    watch.stop();
}
