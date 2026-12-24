void run(int mode) {
    int n = 0, m = 0;
    vector<array<int, 2>> e;
    if (mode == 1) {
        int h = 220, w = 240;
        vector a(h + 2, vector<int>(w + 2));
        for (int i = 1; i <= h; ++i)
            for (int j = 1; j <= w; ++j)
                if (rng() % 12) a[i][j] = ((i + j) & 1) ? ++n : ++m;
        for (int i = 1; i <= h; ++i)
            for (int j = 1; j <= w; ++j)
                if (a[i][j] && ((i + j) & 1))
                    for (int v : {a[i - 1][j], a[i + 1][j], a[i][j - 1], a[i][j + 1]})
                        if (v) e.push_back({a[i][j], v});
    } else {
        n = m = mode == 0 ? 30000 : 85000;
        for (int i = 1; i <= n; ++i) {
            if (mode == 2) e.push_back({i, i});
            for (int j = 0; j < (mode == 2 ? 2 : 7); ++j) {
                int v = 1 + rng() % m;
                e.push_back({i, v});
            }
        }
    }
    watch.start();
    BipartiteCover f(n, m, e);
    watch.stop();
    int z = 0;
    for (int v : f.left) z += v;
    for (int v : f.right) z += v;
    assert(z == f.size && f.left == f.required_left);
    for (auto [u, v] : e) assert(f.left[u] || f.right[v]);
    consume(f.size);
    consume(f.left);
    consume(f.right);
    consume(f.required_left);
    consume(f.required_right);
}
