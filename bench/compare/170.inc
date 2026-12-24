void run(int mode) {
    int n = mode == 0 ? 350000 : mode == 1 ? 680000 : 390000;
    vector<i128> a(n);
    for (int i = 0; i < n; ++i) {
        if (!mode)
            a[i] = int64_t(rng());
        else if (mode == 1) {
            u64 hi = rng();
            u64 lo = rng();
            a[i] = i128((u128(hi) << 64) | lo);
        } else
            a[i] = i % 3 == 0   ? numeric_limits<i128>::min()
                   : i % 3 == 1 ? numeric_limits<i128>::max()
                                : 0;
    }
    vector<string> out(n);
    watch.start();
    for (int i = 0; i < n; ++i) out[i] = to_decimal(a[i]);
    watch.stop();
    consume(out);
}
