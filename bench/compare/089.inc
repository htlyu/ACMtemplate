void run(int mode) {
    int n = mode == 0 ? 120000 : mode == 1 ? 280000 : 2;
    int m = mode == 0 ? 400000 : mode == 1 ? 900000 : 1100000;
    bool directed = mode == 0;
    vector<array<int, 2>> e(m);
    int u = 1;
    for (int i = 0; i < m; ++i) {
        int v = i == m - 1 ? 1 : mode == 2 ? 3 - u : rng() % n + 1;
        e[i] = {u, v};
        if (!directed && mode != 2 && rng() & 1) swap(e[i][0], e[i][1]);
        u = v;
    }
    if (mode != 2) shuffle(e.begin(), e.end(), rng);
    watch.start();
    auto result = euler_path(n, e, directed, true);
    watch.stop();
    assert(result);
    consume(result->vertices);
    consume(result->edges);
}
