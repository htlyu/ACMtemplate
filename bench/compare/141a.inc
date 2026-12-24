void run(int mode) {
    int n;
    vector<pair<int, int>> w;
    if (!mode) {
        int m = 132, t = 0;
        n = m * (m + 1);
        for (int i = 0; i < 2 * m; ++i) {
            t += m + (i & 1) + (i == 18 || i == 193) - (i == 74 || i == 241);
            w.emplace_back(t, t);
        }
    } else {
        n = 430 * 61 + 30;
        for (int q = 1; q <= 2 * n / 61; ++q)
            if (rng() % 3 == 0) {
                int l = q * 61, r = l;
                if (mode == 2 && q % 7 == 0)
                    ++r;
                else {
                    l += rng() & 1;
                    r = l;
                }
                w.emplace_back(l, r);
            }
    }
    watch.start();
    auto z = min_flips(n, w);
    watch.stop();
    consume(z.value_or(-1));
}
