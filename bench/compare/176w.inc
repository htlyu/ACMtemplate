void run(int mode) {
    int n = mode == 0 ? 50000 : mode == 1 ? 100000 : 900;
    int q = mode == 0 ? 120000 : mode == 1 ? 200000 : 41000;
    vector<int> keys(n + q);
    for (auto& x : keys) x = int64_t(rng());
    if (mode == 1)
        for (int i = 0; i < q; i++) keys[n + i] = keys[i];
    u64 salt = rng();
    auto make = []<class T>(u64 s) {
        if constexpr (constructible_from<T, SaltedHash>)
            return T(SaltedHash{s});
        else
            return T(0, SaltedHash{s});
    };
    watch.start();
    auto table = make.template operator()<PbdsMap>(salt);
    for (int i = 0; i < n; i++) table[keys[i]] = i + 1;
    watch.split();
    for (int i = 0; i < q; i++) {
        consume(table[keys[i]]);
        consume(bool(table.erase(keys[i])));
        table[keys[i + n]] = n + i + 1;
    }
    for (int i = q; i < q + n; i++) consume(table[keys[i]]);
}
