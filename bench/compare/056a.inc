void run(int mode) {
    int n = 42001;
    vector<array<int, 5>> p(n);
    for (int i = 0; i < n; i++) {
        p[i] = {i, (int)rng(), (int)rng(), (int)rng(), 1};
        p[i][mode == 0 ? 2 : 3] = mode == 2 ? (n - i) / 51 : -i;
    }
    ranges::shuffle(p, rng);
    watch.start();
    consume((i128)dominance_chain(p).value());
}