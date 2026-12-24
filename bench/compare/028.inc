void run(int mode) {
    int n = mode == 0 ? 42000 : mode == 1 ? 150000 : 190000;
    vector<array<int, 4>> rects(n);
    for (auto& r : rects)
        for (int& x : r)
            x = mode == 0   ? (int)(rng() % 200001) - 100000
                : mode == 1 ? (int)(rng() % 2000000000001ULL) - 1000000000000LL
                            : (int)(rng() % 16) - 8;
    watch.start();
    consume(rectangle_union_area(rects));
}
