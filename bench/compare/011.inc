void run(int mode) {
    if (mode == 3) {
        vector<vector<int>> sets(1024, vector<int>(257));
        for (auto& v : sets)
            for (auto& x : v) x = rng();
        watch.start();
        for (auto& v : sets) {
            Ranks s(v);
            consume(s.id);
            consume(s.value);
        }
        return;
    }

    int n = mode == 1 ? 1000000 : 300000;
    vector<int> a(n + 1);
    for (auto& x : a) x = mode == 2 ? rng() % 4 : (int)rng();
    watch.start();
    Ranks r(a);
    consume(r.id);
    consume(r.value);
}
