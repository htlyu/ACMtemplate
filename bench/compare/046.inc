void run(int mode) {
    int n = mode == 0 ? 13000 : mode == 1 ? 43000 : 15000;
    int m = mode == 0 ? 47000 : mode == 1 ? 145000 : 190000;
    vector<array<int, 3>> edges(m);
    for (int i = 0; i < m; ++i) {
        auto& [u, v, w] = edges[i];
        if (i < n - 1) {
            u = i + 2;
            v = 1 + rng() % (u - 1);
        } else {
            u = 1 + rng() % n;
            v = mode == 2 && i % 4 ? u : 1 + rng() % n;
        }
        w = mode == 2 ? static_cast<int>(rng() % 24) : static_cast<int>(rng());
    }
    watch.start();
    auto ans = minimum_spanning_width(n, move(edges));
    consume(ans.value_or(-1));
}
