void run(int mode) {
    int n = mode ? 200000 : 100000;
    uniform_int_distribution<int> coord(-1000000000, 1000000000);
    vector<array<int, 4>> ops(n);
    for (int i = 0; i < n; ++i) {
        auto& [x, y, a, b] = ops[i];
        x = coord(rng);
        y = coord(rng);
        a = coord(rng);
        b = coord(rng);
        if (mode == 1) {
            x = i - n / 2;
            y = -x * x;
            a = 2 * ((int)(rng() % (i + 1)) - n / 2);
            b = 1;
        }
        if (mode == 2) {
            a = i % 3 - 1;
            b = 0;
        }
    }
    watch.start();
    auto ans = prefix_dot_product(ops);
    watch.stop();
    consume(ans);
}
