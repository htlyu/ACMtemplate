void run(int mode) {
    int n = mode == 1 ? 768 : mode == 2 ? 1 : 384;
    int m = mode == 2 ? 300000 : n, q = mode == 3 ? 2000000 : mode == 1 ? 500000 : 200000;
    vector<vector<int>> a(n + 1, vector<int>(m + 1));
    for (auto& row : a)
        if (mode == 2)
            iota(row.begin(), row.end(), LLONG_MIN);
        else
            for (auto& v : row) v = (int)rng();
    vector<array<int, 4>> op(q);
    for (auto& [x1, y1, x2, y2] : op) {
        x1 = 1 + rng() % n;
        x2 = 1 + rng() % n;
        y1 = 1 + rng() % m;
        y2 = 1 + rng() % m;
        if (x1 > x2) swap(x1, x2);
        if (y1 > y2) swap(y1, y2);
    }
    watch.start();
    SparseTable2D s(a);
    watch.split();
    for (auto [x1, y1, x2, y2] : op) consume(s.query(x1, y1, x2, y2));
}
