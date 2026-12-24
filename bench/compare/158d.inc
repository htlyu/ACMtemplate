template <size_t N> void dense_binary(int stride) {
    constexpr int n = N - 1;
    int rank = n / stride, m = rank + rank / 5 + 1;
    vector<bitset<N>> a(m + 1);
    bitset<N> x;
    for (int j = stride; j <= n; j += stride) x[j] = rng() & 1;
    for (int i = 1; i <= m; i++) {
        for (int j = stride; j <= n; j += stride) a[i][j] = rng() & 1;
        a[i][0] = (a[i] & x).count() & 1;
    }
    watch.start();
    auto ans = xor_gauss(a, n);
    watch.stop();
    assert(ans.rank == rank && ans.x && ans.unique() == (rank == n));
    consume(ans.rank);
    for (int j = 1; j <= n; j++) {
        bool v = ans.x->at(j);
        assert(v == x[j]);
        consume(v);
    }
}
void run(int mode) {
    if (mode == 0)
        dense_binary<1537>(1);
    else if (mode == 1)
        dense_binary<3585>(1);
    else
        dense_binary<8193>(8);
}
