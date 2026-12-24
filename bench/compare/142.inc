void run(int mode) {
    int n = mode == 0   ? 1500000
            : mode == 1 ? 3000000
                        : 6400000,
        m = mode == 0   ? 13
            : mode == 1 ? 1
                        : 1000;
    string a(n + 1, '0');
    if (!mode)
        for (int i = 1; i < n; i++)
            if (i % 11 && rng() % 3) a[i] = '1';
    if (mode == 2)
        for (int i = 1; i < n; i++)
            if (i % 997) a[i] = '1';
    watch.start();
    auto ans = dice_path(a, m);
    watch.stop();
    consume(bool(ans));
    if (ans) consume(*ans);
}
