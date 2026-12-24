void run(int mode) {
    int n = 95000;
    vector<int> a(n), q(n);
    for (int i = 0; i < n; i++) {
        a[i] = mode == 0 ? i : mode == 1 ? int64_t(rng()) : int64_t(rng() % 4096);
        q[i] = 1 + rng() % n;
    }
    watch.start();
    OrderedBag bag;
    for (int x : a) bag.insert(x);
    watch.split();
    for (int i = 0; i < n; i++) {
        if (mode == 1) {
            consume(bag.rank(a[i]));
            consume(bag.kth(q[i]));
        } else {
            consume(bag.erase(a[i]));
            consume(bag.predecessor(a[i]));
            consume(bag.successor(a[i]));
        }
    }
}
