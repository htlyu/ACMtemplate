void run(int mode) {
    int n = mode == 0 ? 524288 : mode == 1 ? 1048576 : 786432;
    int k = mode == 0 ? 1024 : mode == 1 ? 2048 : 1024;
    vector<int> a{LLONG_MAX};
    for (int j = 62; j >= 1; --j)
        for (int i = 0; i < k; ++i) a.push_back((1LL << j) + i % 2);
    for (int i = 0; i < n; ++i) a.push_back(i % 2);
    if (mode) {
        for (int i = 1; i < ssize(a); ++i) a[i] = ~a[i];
        if (mode == 2) reverse(a.begin() + 1, a.end());
    }
    watch.start();
    int ans = count_inversions(a);
    watch.stop();
    assert(a[0] == LLONG_MAX && is_sorted(a.begin() + 1, a.end()));
    auto inner = [](int len) { return len / 2 * (len / 2 - 1) / 2; };
    int expected = inner(n) + 62 * inner(k) + 62 * 61 / 2 * k * k + n * 62 * k;
    if (mode == 1) expected = n / 2 * (n / 2 + 1) / 2 + 62 * (k / 2) * (k / 2 + 1) / 2;
    assert(ans == expected);
    consume(ans);
    consume(a);
}
