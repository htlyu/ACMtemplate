void run(int mode) {
    int n = mode == 0 ? 90000 : mode == 1 ? 240000 : 200000;
    vector<pair<int, int>> a(n);
    for (auto& [x, y] : a) {
        x = mode == 0 ? rng() % 10000000 : mode == 1 ? rng() : LLONG_MIN;
        y = mode == 0 ? rng() % 10000000 : mode == 1 ? rng() : LLONG_MAX;
    }
    watch.start();
    auto v = top_k_penalty(move(a));
    watch.stop();
    consume(v);
}
