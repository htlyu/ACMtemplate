void run(int mode) {
    int n = mode == 0 ? 100000 : mode == 1 ? 200000 : 262144;
    vector<array<int, 3>> edges;
    for (int i = 1; i < n; ++i) {
        int w = mode == 2 ? countr_zero((unsigned)i) : mode ? 0 : (int)rng();
        edges.push_back({i, i + 1, w});
    }
    if (mode != 2)
        while (ssize(edges) < (mode ? 600000 : 400000)) {
            int u = 1 + rng() % n, v = 1 + rng() % n, w = mode ? 0 : (int)rng();
            edges.push_back({u, v, w});
        }
    shuffle(edges.begin(), edges.end(), rng);
    watch.start();
    auto a = boruvka(n, edges);
    watch.stop();
    consume(bool(a));
    consume(a.value_or(0));
}
