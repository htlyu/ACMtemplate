void run(int mode) {
    int m = mode == 0 ? 35000 : mode == 1 ? 80000 : 120000;
    int q = mode == 0 ? 40000 : mode == 1 ? 80000 : 60000;
    vector<array<int, 5>> updates(m);
    vector<array<int, 4>> queries(q);
    auto box = [&](auto& r) {
        int x = mode == 2 ? 1024 : 1000000000, y = mode == 2 ? 4 : 1000000000;
        r[0] = 1 + rng() % x;
        r[1] = 1 + rng() % y;
        r[2] = 1 + rng() % x;
        r[3] = 1 + rng() % y;
        if (r[0] > r[2]) swap(r[0], r[2]);
        if (r[1] > r[3]) swap(r[1], r[3]);
    };
    for (auto& r : updates) box(r), r[4] = (int)(rng() % 2000001) - 1000000;
    for (auto& r : queries) box(r);
    watch.start();
    auto a = offline_rectangle_sum(updates, queries);
    watch.stop();
    consume(a);
}
