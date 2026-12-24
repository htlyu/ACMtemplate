void run(int mode) {
    int n = mode == 0 ? 780 : mode == 1 ? 1700 : 470;
    vector w(n + 1, vector<optional<int>>(n + 1));
    for (int i = 1; i <= n; ++i) {
        if (mode == 1) {
            for (int k = 0; k < 15; ++k) {
                int j = k ? 1 + rng() % n : i;
                w[i][j] = int64_t(rng());
            }
        } else
            for (int j = 1; j <= n; ++j) {
                if (mode == 2)
                    w[i][j] = -1;
                else if (i == j || rng() % 6)
                    w[i][j] = int64_t(rng() % 2000000001) - 1000000000;
            }
    }
    watch.start();
    auto a = maximum_assignment(w);
    watch.stop();
    assert(a && ssize(a->right) == n + 1 && !a->right[0]);
    vector<int> used(n + 1);
    i128 sum = 0;
    for (int j = 1; j <= n; ++j) {
        int i = a->right[j];
        assert(1 <= i && i <= n && !used[i] && w[i][j]);
        ++used[i];
        sum += *w[i][j];
    }
    assert(a->weight == sum);
    consume(sum);
}
