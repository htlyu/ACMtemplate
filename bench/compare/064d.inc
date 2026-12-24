void run(int mode) {
    int n = mode == 0 ? 262144 : mode == 1 ? 160000 : 131072;
    vector<int> p(n + 1);
    iota(p.begin(), p.end(), 0LL);
    if (mode != 2) shuffle(p.begin() + 1, p.end(), rng);
    vector<array<int, 3>> edges;
    for (int i = 1; i < n; i++) {
        if (mode == 2 && i == n / 2) continue;
        int w = mode == 0 ? -i : mode == 1 ? LLONG_MAX : countr_zero((u64)i);
        edges.push_back({p[i], p[i + 1], w});
        if (mode == 1) {
            for (int j = 0; j < 7; ++j)
                edges.push_back({p[i], 1 + int64_t(rng() % n), LLONG_MAX});
        }
        if (mode == 2) {
            edges.push_back({i, i, LLONG_MIN});
            edges.push_back({i + 1, i, w});
        }
    }
    shuffle(edges.begin(), edges.end(), rng);
    watch.start();
    auto ans = boruvka(n, edges);
    watch.stop();
    if (mode == 0) assert(ans && *ans == -i128(n) * (n - 1) / 2);
    if (mode == 1) assert(ans && *ans == i128(n - 1) * LLONG_MAX);
    if (mode == 2) assert(!ans);
    consume(bool(ans));
    consume(ans.value_or(0));
}
