void run(int mode) {
    int n = mode ? 1000000 : 200000;
    vector<array<int, 3>> limits;
    limits.reserve(n);
    for (int i = 1; i <= n; ++i) {
        if (!mode) {
            int l = 1 + rng() % n, r = 1 + rng() % n;
            if (l > r) swap(l, r);
            int k = 1 + rng() % (r - l + 1);
            limits.push_back({l, r, k});
        } else if (mode == 1) {
            limits.push_back({1, i, (i + 1) / 2});
        } else {
            limits.push_back({1, n, i});
        }
    }
    if (mode == 1) shuffle(limits.begin(), limits.end(), rng);
    watch.start();
    auto a = minimum_ones(n, limits);
    watch.stop();
    consume(a);
}
