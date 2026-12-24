void run(int mode) {
    int n = 100000;
    vector<pair<int, int>> w;
    for (int l : mode == 0   ? array<int, 4>{20000, 30000, 110000, 120000}
                 : mode == 1 ? array<int, 4>{20000, 30000, 70000, 110000}
                             : array<int, 4>{21000, 38000, 141000, 176000})
        for (int i = 0; i < 25; i++) w.emplace_back(l + 20 * i, l + 20 * i + 15);
    watch.start();
    auto a = min_flips(n, w);
    watch.stop();
    consume(a.value_or(-1));
}
