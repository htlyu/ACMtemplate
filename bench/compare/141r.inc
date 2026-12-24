void run(int mode) {
    int n;
    vector<pair<int, int>> w;
    if (!mode) {
        int m = 180, t = 0;
        n = m * (m + 1);
        for (int i = 0; i < 2 * m; i++) {
            t += m + (i & 1);
            w.emplace_back(t, t);
        }
    } else if (mode == 1) {
        n = 25001;
        for (int i = 2; i < 2 * n; i += 2)
            if (rng() % 17 == 0) w.emplace_back(i, i);
    } else {
        n = 50001;
        for (int i = 0; i < 2 * n; i += 247) {
            int t = i + rng() % 211;
            if (t < 2 * n && t != n) w.emplace_back(t, t);
        }
    }
    watch.start();
    auto z = min_flips(n, w);
    watch.stop();
    consume(z.value_or(-1));
}