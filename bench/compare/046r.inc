void run(int mode) {
    int n = mode == 0 ? 65533 : 48011;
    vector<array<int, 3>> edges;
    if (!mode) {
        int step = LLONG_MAX / (3 * n);
        for (int i = 0; i < 3 * n; ++i)
            edges.push_back({i % n + 1, (i + 1) % n + 1, LLONG_MIN + step * i});
    } else if (mode == 1) {
        for (int i = 2; i <= n; ++i) {
            edges.push_back({i - 1, i, (int)rng()});
            edges.push_back({i, i, LLONG_MIN});
            edges.push_back({i, i, LLONG_MAX});
        }
        edges[0][2] = LLONG_MIN;
        edges[3][2] = LLONG_MAX;
        shuffle(edges.begin(), edges.end(), rng);
    } else {
        for (int i = 2; i < n; ++i) {
            edges.push_back({i - 1, i, 0});
            edges.push_back({2, n, -1 - (int)(rng() % 99999)});
            edges.push_back({2, n, 1 + (int)(rng() % 99999)});
        }
        edges[1][2] = -1;
        shuffle(edges.begin(), edges.end(), rng);
    }
    watch.start();
    auto ans = minimum_spanning_width(n, move(edges));
    i128 expect = mode == 0   ? (i128)(n - 2) * (LLONG_MAX / (3 * n))
                  : mode == 1 ? i128(LLONG_MAX) - LLONG_MIN
                              : 1;
    assert(ans && *ans == expect);
    consume(ans.value_or(-1));
}
