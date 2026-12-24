void run(int mode) {
    int n = 320001;
    vector<int> target(n + 1);
    for (int i = 1; i <= n; i++)
        target[i] = mode == 0   ? i - 1 - (i == n)
                    : mode == 1 ? (i - 1) / 97 * 97
                                : target[i - 1] + rng() % (i - target[i - 1]);
    watch.start();
    auto p = monotone_dp(n, [&](int j, int i) {
        int d = j - target[i];
        return d * d;
    });
    watch.stop();
    assert(p.second == target);
    consume(p);
}
