void run(int mode) {
    vector<i128> a;
    for (int i = 0; i < 49; ++i) a.push_back(i % 2);
    i128 lo = 0, hi = 1, sum = 24;
    bool high = mode == 1;
    for (;;) {
        int n = a.size(), t = (n + 3) / 4;
        i128 y = high ? hi + (n * hi - sum + t - 1) / t : lo - (sum - n * lo) / t - 1;
        if (max(y, hi) - min(y, lo) > i128(LLONG_MAX) - LLONG_MIN) break;
        if (high)
            a.insert(a.begin() + 1, t, y), hi = y;
        else {
            a.insert(a.begin() + 1, t - 1, y);
            a.insert(a.begin(), y);
            lo = y;
        }
        sum += t * y;
        high = !high;
    }
    vector<int> v(1, 0);
    v.reserve(a.size() + 1);
    i128 bias = mode ? i128(LLONG_MAX) - hi : i128(LLONG_MIN) - lo;
    for (i128 x : a) v.push_back(x + bias);
    if (mode == 2) ranges::shuffle(v.begin() + 1, v.end(), mt19937_64(rng()));
    watch.start();
    auto answer = count_inversions(v);
    watch.stop();
    consume(answer);
    consume(v);
}
