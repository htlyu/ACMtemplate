template <int B> void merge_lists(int mode) {
    int n = mode == 1 ? 110000 : 100000;
    constexpr int k = 256;
    vector<u64> a(n);
    for (auto& x : a) x = mode == 2 ? ~(rng() & 15) : rng();
    watch.start();
    CarryTrie<B> t;
    vector<int> p(k);
    for (int i = 0; i < n; i++) t.insert(p[i % k], a[i]);
    watch.split();
    for (int len = 1; len < k; len *= 2) {
        for (int j = 0; j < k; j += len * 2) {
            t.merge(p[j], p[j + len]);
            t.increment(p[j]);
            consume(t.sum(p[j]));
            consume(p[j + len]);
        }
    }
    for (u64 x : a) {
        consume(t.count(p[0], x + 8));
        consume(t.erase(p[0], x + 8));
        consume(t.sum(p[0]));
    }
}
void run(int mode) {
    if (mode == 0)
        merge_lists<21>(mode);
    else
        merge_lists<64>(mode);
}
