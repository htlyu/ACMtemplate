void run(int mode) {
    int n = mode == 0 ? 15 : 17, h = 1LL << (n - 1);
    vector<int> c(2 * h, LLONG_MAX);
    for (int i = 1; i < h; i++) {
        if (mode == 0) c[i] = (int)(rng() % 2000001) - 1000000;
        if (mode == 1) c[i] = 1 + popcount((u64)i);
        if (mode == 2) c[i] = LLONG_MAX / (n - 1) - (int)(rng() % 17);
    }
    if (!mode)
        for (int i = h; i < 2 * h; i++)
            if (rng() % 5 == 0) c[i] = LLONG_MIN;
    watch.start();
    auto ans = min_partition_cost(c);
    watch.stop();
    consume(ans);
}
