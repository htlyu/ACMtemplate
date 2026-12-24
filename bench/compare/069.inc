void run(int mode) {
    int n = 200000;
    vector<vector<int>> g(n + 1);
    for (int i = 2; i <= n; i++) {
        int p = mode == 2 ? i - 1 : mode ? i / 2 : 1 + rng() % (i - 1);
        g[i].push_back(p);
        g[p].push_back(i);
    }
    Hld h(g);
    int q = mode ? 1 : 10000, k = mode == 2 ? n / 2 : mode ? n : 12, m = mode ? n : 20;
    vector<vector<array<int, 2>>> starts(q);
    vector<vector<int>> targets(q, vector<int>(m));
    vector<int> a(n);
    iota(a.begin(), a.end(), 1);
    for (int t = 0; t < q; t++) {
        for (int j = 0; j < k; j++) {
            swap(a[j], a[j + rng() % (n - j)]);
            int speed = mode == 2 ? (j % 2 ? 1000000 : 1) : 1 + rng() % 12;
            starts[t].push_back({a[j], speed});
        }
        for (int j = 0; j < m; j++) {
            swap(a[j], a[j + rng() % (n - j)]);
            targets[t][j] = a[j];
        }
    }
    watch.start();
    for (int t = 0; t < q; t++) consume(virtual_colors(h, starts[t], targets[t]));
}
