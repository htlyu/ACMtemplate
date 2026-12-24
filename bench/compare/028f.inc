void run(int mode) {
    int n = mode == 0 ? 65000 : mode == 1 ? 128000 : 180000;
    vector<array<int, 4>> rects;
    rects.reserve(n);
    for (int i = 1; i <= n; ++i) {
        int x = (int)rng(), y = (int)rng();
        if (mode == 0) rects.push_back({x, i, y, i + 1});
        if (mode == 1) rects.push_back({i, LLONG_MIN + i, 2 * n + 1 - i, LLONG_MAX - i});
        if (mode == 2) rects.push_back({i % 32, LLONG_MIN, i % 32 + 1, LLONG_MAX});
    }
    watch.start();
    consume(rectangle_union_area(rects));
}
