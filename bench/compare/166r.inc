void run(int mode) {
    int n = mode == 0 ? 520 : mode == 1 ? 1200 : 900;
    int len = mode == 2 ? 13 : 29;
    vector<int> x(n + 1), b(n + 1);
    for (int i = 1; i <= n; ++i) {
        x[i] = mode == 0   ? x[i - 1] + 1 + rng() % 50
               : mode == 1 ? rng() % 5000000
                           : rng() % 7;
        b[i] = mode == 2 ? 11 : 1 + rng() % 80;
    }
    watch.start();
    auto [score, path] = min_ratio_route(x, b, len);
    watch.stop();
    long double price = 0;
    int gain = 0, last = 0;
    for (int i : path) {
        assert(last < i && i <= n);
        price += sqrtl(abs(x[i] - x[last] - len));
        gain += b[i];
        last = i;
    }
    assert(last == n && abs(price / gain - score) < 1e-11L);
    consume(llroundl(score * 1e10L));
    consume(llroundl(price / gain * 1e10L));
}
