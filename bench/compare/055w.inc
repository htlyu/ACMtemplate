void run(int mode) {
    int n = mode == 0   ? 95000
            : mode == 1 ? 600
                        : 25000,
        m = mode == 0   ? 2800
            : mode == 1 ? 40000
                        : 35000;
    vector<array<int, 4>> p(n);
    vector<array<int, 6>> q(m);
    for (auto& [x, y, z, w] : p)
        x = (int)rng(), y = (int)rng(), z = (int)rng(), w = (int)rng();
    for (auto& [x, y, z, X, Y, Z] : q) {
        x = (int)rng(), y = (int)rng(), X = (int)rng(), Y = (int)rng(), z = (int)rng(),
        Z = (int)rng();
        if (z > Z) swap(z, Z);
        if (x > X) swap(x, X);
        if (y > Y) swap(y, Y);
        if (mode == 2) z = Z = p[rng() % n][2];
    }
    watch.start();
    consume(box_sum(p, q));
}
