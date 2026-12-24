void run(int mode) {
    int n = mode == 1 ? 250000 : 150000;
    vector<u64> a(n);
    for (auto& x : a) x = mode == 2 ? ~0ULL : rng();
    watch.start();
    CarryTrie<64> t;
    int root = 0;
    int k = mode == 2 ? 1 : mode == 1 ? 65536 : 4096;
    for (int i = 0; i < k; i++) t.insert(root, a[i]);
    watch.split();
    for (int i = k; i < n; i++) {
        t.increment(root);
        consume(t.erase(root, a[i - k] + (i < 2 * k ? i - k + 1 : k)));
        t.insert(root, a[i]);
        consume(t.sum(root));
        consume(t.erase(root, ~a[i]));
        if (mode != 2 && t.count(root, ~a[i])) consume(t.count(root, a[i]));
    }
}
