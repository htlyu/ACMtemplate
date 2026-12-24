void run(int mode) {
    int q = mode == 0 ? 14000 : 21000, k = mode == 0 ? 11 : mode == 1 ? 31 : 32;
    vector<array<int, 32>> data(q);
    vector<int> out(q), want(q);
    for (int i = 0; i < q; i++) {
        for (int j = 0; j < k; j++)
            data[i][j] = mode ? int64_t(rng()) : int64_t(rng() % 2000000001) - 1000000000;
        auto x = data[i];
        sort(x.begin(), x.begin() + k);
        want[i] = x[(k - 1) / 2];
    }
    int lo = mode ? LLONG_MIN : -1000000000LL, hi = mode ? LLONG_MAX : 1000000000LL;
    watch.start();
    for (int i = 0; i < q; i++)
        out[i] = argmin_int(lo, hi, [&](int x) {
            i128 sum = 0;
            for (int j = 0; j < k; j++) sum += abs((i128)x - data[i][j]);
            return sum;
        });
    watch.stop();
    assert(out == want);
    consume(out);
}
