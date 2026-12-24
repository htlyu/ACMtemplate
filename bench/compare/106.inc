void run(int mode) {
    int n = mode == 0 ? 1600 : mode == 1 ? 5400 : 1700;
    vector<array<int, 2>> e;
    if (mode == 2) {
        for (int i = 2; i <= n; i++) e.push_back({i, i - 1});
    } else {
        for (int i = 0; i < 5 * n; i++) {
            int k = mode == 1 && i % 3 == 0 ? n / 9 : n;
            e.push_back({1 + int64_t(rng() % k), 1 + int64_t(rng() % k)});
        }
    }
    watch.start();
    auto chosen = densest_subgraph(n, e);
    watch.stop();
    vector<char> seen(n + 1);
    for (int i : chosen) {
        assert(1 <= i && i <= n && !seen[i]);
        seen[i] = 1;
    }
    int p = 0, q = chosen.size();
    assert(q);
    for (auto [u, v] : e) p += seen[u] && seen[v];
    if (mode == 2) assert(p == n - 1 && q == n);
    int g = gcd(p, q);
    consume(p / g);
    consume(q / g);
}
