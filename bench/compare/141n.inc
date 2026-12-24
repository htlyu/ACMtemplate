void run(int mode) {
    int n = mode == 0 ? 179 * 11 + 5 : mode == 1 ? 431 * 11 + 5 : 307 * 13 + 6;
    vector<pair<int, int>> windows;
    for (int t = 1; t < 2 * n; ++t) {
        if (mode < 2) {
            if (t % 11 <= 1) windows.emplace_back(t, t);
        } else if (t % 13 <= 1 && rng() % 7 != 0)
            windows.emplace_back(t, t);
    }
    watch.start();
    auto ans = min_flips(n, windows);
    watch.stop();
    consume(ans.value_or(-1));
}
