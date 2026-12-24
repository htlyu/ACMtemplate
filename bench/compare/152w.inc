void run(int mode) {
    int p = mode == 0 ? 4294967291LL : mode == 1 ? 2305843009213693951LL : 1009;
    int n = mode == 0 ? 2800000 : mode == 1 ? 3500000 : 1008;
    vector<vector<int>> ans(mode == 2 ? 4200 : 1);
    watch.start();
    for (auto& a : ans) a = inverses(n, p);
    watch.stop();
    consume(ans);
}
