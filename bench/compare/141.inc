void run(int mode) {
    int n = mode == 0 ? 50000 : mode == 1 ? 100000 : 99999;
    vector<pair<int, int>> w;
    if (!mode) {
        for (int i = 0; i < 72; i++) {
            int l = i * 1388 + rng() % 1300;
            w.emplace_back(l, l + rng() % 6);
        }
    } else if (mode == 1) {
        for (int l : {20000, 60000, 70000, 130000})
            for (int i = 0; i < 25; i++) {
                int a = l + 40 * i;
                w.emplace_back(a, a + 2 + rng() % 28);
            }
    } else
        for (int i = 0; i < 100; i++) {
            int a = i * 2000 + 4 * (rng() % 500);
            w.emplace_back(a, a);
        }
    watch.start();
    auto a = min_flips(n, w);
    watch.stop();
    consume(a.value_or(-1));
}
