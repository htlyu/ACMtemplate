void run(int mode) {
    int n = mode == 0 ? 320000 : mode == 1 ? 540000 : 178000;
    vector<pair<int, int>> nums(n);
    vector<Bezout> bez(n);
    for (int i = 0; i < n; i++) {
        int x = int64_t(rng()), y = int64_t(rng());
        if (mode == 0) x %= 1000000000, y %= 1000000000;
        if (mode == 2) {
            x = i % 3 == 0 ? LLONG_MIN : 7540113804746346429LL;
            y = i % 3 == 0 ? -1 : 4660046610375530309LL;
            if (i % 2) y = -y;
        }
        nums[i] = {x, y};
    }
    watch.start();
    for (int i = 0; i < n; i++) bez[i] = exgcd(nums[i].first, nums[i].second);
    watch.stop();
    for (auto [g, x, y] : bez) consume(tuple{g, x, y});
}
