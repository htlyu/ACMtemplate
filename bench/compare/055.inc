void run(int mode) {
    int n = mode == 0 ? 13000 : 35000, m = mode == 0 ? 15000 : 34000;
    vector<array<int, 4>> p(n);
    vector<array<int, 6>> q(m);
    auto coord = [&]() -> int {
        return mode == 0   ? (int)(rng() % 1000000000)
               : mode == 1 ? (int)rng()
                           : (int)(rng() % 9) - 4;
    };
    for (auto& [x, y, z, w] : p) x = coord(), y = coord(), z = coord(), w = (int)rng();
    for (auto& [x, y, z, X, Y, Z] : q) {
        x = coord(), y = coord(), X = coord(), Y = coord(), z = coord(), Z = coord();
        if (z > Z) swap(z, Z);
        if (x > X) swap(x, X);
        if (y > Y) swap(y, Y);
        if (mode == 2 && rng() % 2) x = X, y = Y, z = Z;
    }
    watch.start();
    consume(box_sum(p, q));
}
