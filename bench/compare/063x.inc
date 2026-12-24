void run(int mode) {
    int runs = mode == 2 ? 4096 : 1;
    vector<vector<array<int, 3>>> input(runs), ask(runs);
    int n = mode == 0 ? 120000 : mode == 1 ? 160000 : 64;
    int m = mode == 0 ? 320000 : mode == 1 ? 400000 : 96;
    int q = mode == 2 ? 32 : 120000;
    auto vertex = [&]() { return 1 + int64_t(rng() % n); };
    for (int t = 0; t < runs; ++t) {
        auto& es = input[t];
        es.reserve(m);
        for (int i = 0; i < m; ++i) {
            int u = vertex(), v = vertex(), w = int64_t(rng());
            if (mode == 1) {
                if (i % 4)
                    v = u;
                else
                    u = (u - 1) % 2048 + 1, v = (v - 1) % 2048 + 1;
                w = (i & 1) ? LLONG_MAX : LLONG_MIN;
            }
            if (mode == 2 && t % 3 == 1) w = 7;
            if (mode == 2 && t % 3 == 2) w = i;
            es.push_back({u, v, w});
        }
        for (int i = 0; i < q; ++i) {
            int k = i % 5 ? es[rng() % m][2] : int64_t(rng());
            ask[t].push_back({vertex(), vertex(), k});
        }
    }
    watch.start();
    for (int t = 0; t < runs; ++t) {
        KruskalTree z(n, move(input[t]), mode == 1 || (t & 1));
        if (runs == 1) watch.split();
        for (auto [u, v, k] : ask[t]) {
            int c = z.component(u, k, k & 1), a = z.lca(u, v);
            consume(c ? z.h.out[c] - z.h.in[c] + 1 : 0);
            consume(c && z.h.is_ancestor(c, v));
            consume(a ? z.weight[a] : 0);
        }
    }
}
