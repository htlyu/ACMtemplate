struct Piece {
    int k, b;
    i128 operator()(int x) const { return (i128)k * x + b; }
};
void run(int mode) {
    int n = mode ? 90000 : 50000, high = 1000000000;
    uniform_int_distribution<int> coord(-high, high);
    vector<array<int, 4>> lines(n);
    vector<int> q(n);
    for (int i = 0; i < n; ++i) {
        auto& [x, y, k, b] = lines[i];
        x = coord(rng);
        y = mode == 1 ? min(high, x + (int)(rng() % 80)) : coord(rng);
        if (x > y) swap(x, y);
        k = coord(rng);
        b = coord(rng);
        q[i] = mode == 1 && i % 2 ? x : coord(rng);
    }
    watch.start();
    LiChao<Piece> t(-high, high, true);
    if (mode == 2) t.add({0, LLONG_MIN});
    for (auto [x, y, k, b] : lines) t.add({k, b}, x, y);
    watch.split();
    for (int x : q) {
        int id = t.query(x);
        consume(id);
        if (id) consume(t.value(id, x));
    }
}
