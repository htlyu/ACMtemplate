void run(int mode) {
    int n = mode ? 230000 : 75000, q = mode ? 500000 : 180000;
    vector<int> key(n), ask(q);
    for (int i = 0; i < n; i++)
        key[i] = mode == 0   ? i
                 : mode == 1 ? (i % 2 ? i / 2 : -1 - i / 2)
                             : int64_t((u64(i) + 1) * 1000000007);
    for (int& x : ask) x = rng() % 4 ? key[rng() % n] : int64_t(rng());
    u64 salt = rng();
    auto make = []<class T>(u64 s) {
        if constexpr (constructible_from<T, SaltedHash>)
            return T(SaltedHash{s});
        else
            return T(0, SaltedHash{s});
    };
    watch.start();
    auto table = make.template operator()<PbdsMap>(salt);
    for (int i = 0; i < n; i++) table[key[i]] = i + 1;
    watch.split();
    for (int x : ask) {
        auto it = table.find(x);
        consume(it == table.end() ? 0LL : it->second);
    }
    consume(ssize(table));
}
