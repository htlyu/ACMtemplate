void run(int mode) {
    int d = mode == 0 ? 8 : mode == 1 ? 16 : 64;
    int n = 98305, m = 450000, groups = (n - 1) / d;
    vector<vector<int>> g(n + 1);
    vector<u64> a(n + 1);
    vector<int> ids(n - 1), queries(m);
    iota(ids.begin(), ids.end(), 2);
    shuffle(ids.begin(), ids.end(), rng);
    for (int z = 0; z < n - 1; z++) {
        int u = z % d ? ids[z - z % d] : 1, v = ids[z];
        g[u].push_back(v);
        g[v].push_back(u);
        a[v] = rng();
    }
    for (int& x : queries) x = ids[(rng() % groups) * d];
    watch.start();
    NeighborhoodXor<32> t(g, a);
    watch.split();
    for (int v : queries) consume(t.query(v));
}
