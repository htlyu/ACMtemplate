void run(int mode) {
    int n = mode ? 145000 : 42000, q = mode ? 205000 : 81000;
    vector<int> a(n);
    vector<pair<int, int>> ops(q);
    auto key = [&]() -> int {
        return mode == 2 ? int64_t(rng() % 35) - 17 : int64_t(rng());
    };
    for (int& x : a) x = key();
    for (auto& [op, x] : ops) {
        op = rng() % 6;
        x = op == 0   ? key()
            : op == 1 ? a[rng() % n]
            : op == 2 ? int64_t(rng() % n) + 1
                      : key();
    }
    watch.start();
    OrderedBag bag;
    for (int x : a) bag.insert(x);
    watch.split();
    for (auto [op, x] : ops) {
        if (!op) bag.insert(x);
        if (op == 1) consume(bag.erase(x));
        if (op == 2) consume(bag.kth(x));
        if (op == 3) consume(bag.rank(x));
        if (op == 4) consume(bag.predecessor(x));
        if (op == 5) consume(bag.successor(x));
    }
}
