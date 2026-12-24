void run(int mode) {
    int n = mode == 0 ? 120000 : mode == 1 ? 215000 : 96000;
    vector<vector<pair<int, int>>> eq(n);
    vector<optional<Congruence>> out(n);
    for (int i = 0; i < n; i++) {
        auto& a = eq[i];
        int x = int64_t(rng());
        if (!mode) {
            int k = 3 + rng() % 7;
            for (int j = 0; j < k; j++) a.emplace_back(1 + rng() % 11, x);
        } else if (mode == 1) {
            int u = 1 + rng() % 1000000000, v = 1 + rng() % 1000000000;
            a = {{u, x}, {v, x}, {u, x % u}, {v, x % v}};
        } else {
            int u = LLONG_MAX - i % 79;
            a.emplace_back(u, LLONG_MIN);
            for (int j = 1; j <= 12; j++) a.emplace_back(u % j ? u : u / j, LLONG_MIN);
        }
        if (i % 5 == 0) a.back().second ^= 1;
    }
    watch.start();
    for (int i = 0; i < n; i++) out[i] = crt(eq[i]);
    watch.stop();
    for (auto& v : out) {
        consume(bool(v));
        if (v) consume(pair{v->residue, v->modulus});
    }
}
