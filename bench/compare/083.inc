void run(int mode) {
    int n = mode ? 500000 : 100000;
    vector<array<int, 3>> edges;
    edges.reserve(3 * n);
    if (!mode) {
        for (int i = 1; i < n; i += 2) {
            edges.push_back({i, i + 1, 0});
            edges.push_back({i + 1, i, 0});
        }
        for (int i = 0; i < 2 * n; ++i) {
            int u = rng() % n + 1, v = rng() % n + 1;
            if (u > v) swap(u, v);
            edges.push_back(
                {u, v, (u - 1) / 2 == (v - 1) / 2 ? 0 : static_cast<int>(rng() % 100)});
        }
        shuffle(edges.begin(), edges.end(), rng);
    } else if (mode == 1) {
        for (int u = 1; u < n; ++u) {
            edges.push_back({u, u + 1, 1});
            int v = u + 1 + rng() % (n - u);
            edges.push_back({u, v, static_cast<int>(rng() % 10000000)});
        }
    } else {
        for (int u = 1; u < n; ++u) edges.push_back({u, u + 1, 0});
        edges.push_back({n, 1, 1});
    }
    watch.start();
    auto x = least_assignment(n, edges, -100);
    watch.stop();
    consume(x);
}
