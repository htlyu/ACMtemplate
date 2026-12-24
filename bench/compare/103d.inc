void run(int mode) {
    int n = mode == 0 ? 430 : mode == 1 ? 1400 : 450;
    vector w(n + 1, vector<optional<int>>(n + 1));
    for (int i = 1; i <= n; ++i) {
        if (mode == 1) {
            w[i][i] = 1;
            if (i < n) w[i][i + 1] = 3;
        } else
            for (int j = 1; j <= n; ++j) {
                if (!mode)
                    w[i][j] = i - j;
                else if (j < n)
                    w[i][j] = rng() % 10;
            }
    }
    watch.start();
    auto a = maximum_assignment(w);
    watch.stop();
    if (mode == 2) {
        assert(!a);
        consume(0);
        return;
    }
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
