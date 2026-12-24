void run(int mode) {
    int n = 210000;
    vector<pair<int, int>> a(n);
    for (int i = 0; i < n; i++)
        a[i] = {mode == 0   ? i * 2
                : mode == 1 ? -i
                            : int64_t(rng() % 51),
                mode == 2 ? int64_t(rng() % 13) : i};
    watch.start();
    auto v = top_k_penalty(move(a));
    watch.stop();
    consume(v);
}
