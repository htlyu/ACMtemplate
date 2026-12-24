void run(int mode) {
    int n = mode == 0 ? 200000 : 500000;
    vector<vector<int>> g(n + 1);
    vector<int> color(n + 1);
    for (int i = 2; i <= n; ++i) {
        int p = mode == 0 ? 1 + rng() % (i - 1) : mode == 1 ? i / 2 : i - 1;
        g[p].push_back(i);
        g[i].push_back(p);
    }
    for (int i = 1; i <= n; ++i)
        color[i] = mode == 0   ? 1000000000 - (int)(rng() % n)
                   : mode == 1 ? (int)(rng() % 256) * n
                               : (int)(rng() % 1329) - 500;
    Hld h(g);
    watch.start();
    auto a = subtree_modes(h, color);
    watch.stop();
    consume(a);
}
