void run(int mode) {
    int n = mode == 0 ? 45000 : 125000, m = mode == 0 ? 50000 : 120000;
    vector<array<int, 3>> p(n);
    vector<array<int, 4>> q(m);
    auto coord = [&]() -> int {
        return mode == 0   ? (int)(rng() % 1000000000)
               : mode == 1 ? (int)rng()
                           : (int)(rng() % 9) - 4;
    };
    for (auto& [x, y, w] : p) x = coord(), y = coord(), w = (int)rng();
    for (auto& [x, y, X, Y] : q) {
        x = coord(), y = coord(), X = coord(), Y = coord();
        if (x > X) swap(x, X);
        if (y > Y) swap(y, Y);
        if (mode == 2 && rng() % 2) x = X, y = Y;
    }
    watch.start();
    consume(rectangle_sum(p, q));
}
