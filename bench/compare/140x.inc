void run(int mode) {
    int n = 17, h = 1LL << (n - 1);
    vector<int> a(2 * h);
    for (int j = 1; j < 2 * h; ++j) a[j] = 1 + rng() % 100000;
    if (mode == 0) a[h + 1] = LLONG_MIN;
    if (mode == 1) a[h + 1] = LLONG_MAX;
    if (mode == 2) a[5] = LLONG_MAX / (n - 1);
    watch.start();
    auto v = min_partition_cost(a);
    watch.stop();
    consume(v);
}