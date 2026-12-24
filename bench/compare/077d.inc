void run(int mode) {
    vector<array<int, 3>> e;
    int n;
    if (mode != 2) {
        int L = 4000, z = L + 2, d = z + 1;
        n = d + 2 * L;
        for (int i = 2; i < z; i++) e.push_back({i, i + 1, 0});
        for (int p = 1; p >= 0; p--)
            for (int i = 2 * L - 2 + p; i >= 0; i -= 2)
                e.push_back({d + i, d + i + 1, 1});
        for (int i = d; i <= n; i++) e.push_back({z, i, 0});
        e.push_back({1, 2, 0});
        e.push_back({1, d, 1});
        if (mode) ranges::reverse(e);
    } else {
        int width = 512;
        n = 64 * (width + 1);
        for (int b = 0; b < 64; b++)
            for (int p = 0; p <= 1; p++)
                for (int i = p; i < width; i += 2) {
                    int u = b * (width + 1) + i + 1;
                    e.push_back({u, u + 1, -1});
                }
    }
    watch.start();
    consume(bellman_ford(n, e, mode == 2 ? 0 : 1));
    watch.stop();
}
