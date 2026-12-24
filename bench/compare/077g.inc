void run(int mode) {
    int w = 256, chains = mode ? 32 : 1, n = 1 + (w + 1) * chains;
    vector<array<int, 3>> e(1024 * w, {1, 1, 0});
    for (int i = 0; i < chains; ++i) {
        int at = (32 * i + (mode == 2 ? i : 7)) * w;
        for (int p : {0, 1})
            for (int j = p; j < w; j += 2) {
                int u = 2 + i * (w + 1) + j;
                e[at++] = {u, u + 1, -1};
            }
    }
    watch.start();
    auto d = bellman_ford(n, e, mode ? 0 : 2);
    watch.stop();
    consume(d);
}
