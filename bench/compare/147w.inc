void run(int mode) {
    int n = 490000;
    watch.start();
    auto p = monotone_dp(n, [&](int j, int i) -> i128 {
        i128 d = j - (mode == 0 ? i / 3 : mode == 1 ? 0 : (i - 1) / 100 * 100);
        return d * d * (i128(1) << 70);
    });
    watch.stop();
    consume(p);
}
