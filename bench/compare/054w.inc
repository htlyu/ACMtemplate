void run(int mode) {
    int n = mode == 0   ? 280000
            : mode == 1 ? 1500
                        : 90000,
        m = mode == 0   ? 5000
            : mode == 1 ? 220000
                        : 100000;
    vector<array<int, 3>> p(n);
    vector<array<int, 4>> q(m);
    for (auto& [x, y, w] : p) x = (int)rng(), y = (int)rng(), w = (int)rng();
    for (auto& [x, y, X, Y] : q) {
        x = (int)rng(), y = (int)rng(), X = (int)rng(), Y = (int)rng();
        if (x > X) swap(x, X);
        if (y > Y) swap(y, Y);
        if (mode == 2) y = Y = p[rng() % n][1];
    }
    watch.start();
    consume(rectangle_sum(p, q));
}
