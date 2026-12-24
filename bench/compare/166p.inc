void run(int mode) {
    int n = 2400, len = mode == 0 ? 29 : 13;
    vector<int> x(n + 1), b(n + 1);
    for (int i = 1; i <= n; i++) {
        x[i] = mode == 0   ? x[i - 1] + 1 + rng() % 50
               : mode == 1 ? rng() % 1000000
                           : ((i / 3) % 53) * 13 + i % 2;
        b[i] = mode == 2 ? 17 : 1 + rng() % 80;
    }
    watch.start();
    auto [value, path] = min_ratio_route(x, b, len);
    watch.stop();
    int last = 0, sum = 0;
    long double price = 0;
    for (int v : path) {
        assert(last < v && v <= n);
        price += sqrtl(abs(x[v] - x[last] - len));
        sum += b[v];
        last = v;
    }
    assert(last == n && abs(value - price / sum) < 1e-11L);
    consume(llroundl(value * 1e10L));
    consume(llroundl(price / sum * 1e10L));
}
