template <size_t N> void binary_solve(bool sparse) {
    constexpr int n = N - 1;
    int m = n + n / 5, r = sparse ? n / 2 : n;
    vector<bitset<N>> a(m + 1);
    bitset<N> x;
    for (int i = 1; i <= r; i++) {
        int k = sparse ? 2 * i : i;
        x[k] = rng() & 1;
        a[i][k] = 1;
        if (!sparse) {
            for (int j = k + 1; j <= n; j++) a[i][j] = rng() & 1;
            if (i > 1) a[i] ^= a[1 + rng() % (i - 1)];
        }
    }
    for (int i = r + 1; i <= m; i++) a[i] = a[1 + rng() % r];
    for (int i = 1; i <= m; i++) a[i][0] = (a[i] & x).count() & 1;
    shuffle(a.begin() + 1, a.end(), rng);
    watch.start();
    auto ans = xor_gauss(a, n);
    watch.stop();
    assert(ans.rank == r && ans.x && ans.unique() == (n == r));
    consume(ans.rank);
    for (int j = 1; j <= n; j++) {
        bool v = ans.x->at(j);
        assert(v == x[j]);
        consume(v);
    }
}
void run(int mode) {
    if (mode == 0)
        binary_solve<1537>(false);
    else if (mode == 1)
        binary_solve<3585>(false);
    else
        binary_solve<6145>(true);
}
