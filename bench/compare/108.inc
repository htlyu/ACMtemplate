void run(int mode) {
    int n = mode == 0 ? 620 : mode == 1 ? 540 : 630;
    vector<int> topo(n);
    iota(topo.begin(), topo.end(), 1LL);
    vector<array<int, 2>> e;
    if (mode == 0) {
        shuffle(topo.begin(), topo.end(), rng);
        for (int i = 0; i < n; i++)
            for (int j = i + 1; j < n; j++)
                if (rng() % 65 == 0) e.push_back({topo[i], topo[j]});
    } else if (mode == 1) {
        for (int i = 1; i <= n; i++)
            for (int j = i + 1; j <= min(n, i + 8); j++) e.push_back({i, j});
    } else {
        int h = 2 * n / 3;
        for (int i = 1; i < h; i++) e.push_back({i, h});
        for (int j = h + 1; j <= n; j++)
            for (int k = 0; k < 10; k++) e.push_back({h, j});
    }
    shuffle(e.begin(), e.end(), rng);
    watch.start();
    Antichain a(n, e);
    watch.stop();
    vector<vector<int>> g(n + 1);
    for (auto [u, v] : e) g[u].push_back(v);
    vector<char> blocked(n + 1);
    for (int u : topo) {
        assert(!a.chosen[u] || (!blocked[u] && a.possible[u]));
        if (blocked[u] || a.chosen[u])
            for (int v : g[u]) blocked[v] = 1;
    }
    assert(ranges::count(a.chosen, 1) == a.width);
    if (mode == 1) assert(a.width == 1);
    if (mode == 2) assert(a.width == 2 * n / 3 - 1);
    consume(a.width);
    consume(a.possible);
}
