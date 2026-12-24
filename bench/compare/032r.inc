void run(int mode) {
    int n = 200000;
    uniform_int_distribution<int> coord(-1000000000, 1000000000);
    vector<array<int, 4>> ops(n);
    for (int i = 0; i < n; ++i) {
        auto& [x, y, a, b] = ops[i];
        x = coord(rng);
        y = coord(rng);
        a = coord(rng);
        b = coord(rng);
        if (mode == 1) x %= 5, y %= 5;
        if (mode == 2) a = (b % 2 ? -2 : 2) * b;
    }
    watch.start();
    auto ans = prefix_dot_product(ops);
    watch.stop();
    consume(ans);
}
