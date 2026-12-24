template <int B> void arbitrary(int mode, int n) {
    vector<int> p(n + 1), order(n);
    vector<u64> a(n + 1);
    iota(order.begin(), order.end(), 1LL);
    shuffle(order.begin(), order.end(), rng);
    for (int i = 0; i < n; i++) {
        int x = order[i];
        if (i) {
            int j = mode == 0    ? rng() % i
                    : mode == 1  ? i - 1
                    : i <= n / 2 ? i - 1
                                 : i - n / 2;
            p[x] = order[j];
        }
        a[x] = mode == 1 ? ~u64(i) : rng();
    }
    watch.start();
#if BASELINE
    vector<vector<int>> g(n + 1);
    for (int i = 1; i <= n; i++)
        if (p[i]) g[p[i]].push_back(i);
    consume(subtree_distance_xor<B>(Hld(g, order[0]), a));
#else
    consume(subtree_distance_xor<B>(p, a));
#endif
    watch.stop();
}
void run(int mode) {
    if (mode == 0)
        arbitrary<64>(mode, 100003);
    else if (mode == 1)
        arbitrary<1>(mode, 525013);
    else
        arbitrary<63>(mode, 100003);
}
