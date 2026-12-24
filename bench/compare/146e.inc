void run(int mode) {
    int n = 180000;
    vector<pair<int, int>> a(n);
    for (int i = 0; i < n; i++) {
        if (mode == 0) a[i] = {int64_t(rng() % 100), int64_t(rng())};
        if (mode == 1) a[i] = {int64_t(rng()), int64_t(rng() % 31)};
        if (mode == 2) a[i] = {int64_t(i % 17 ? i : -i), i * i};
    }
    if (mode == 2) shuffle(a.begin(), a.end(), rng);
    watch.start();
    auto ans = top_k_penalty(move(a));
    watch.stop();
    consume(ans);
}
