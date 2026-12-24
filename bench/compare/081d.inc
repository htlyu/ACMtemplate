void run(int mode) {
    int q = 1LL << (mode == 1 ? 19 : 17);
    vector<int> a{q};
    for (int d = q / 2; d; d /= 2) a.push_back(q + d);
    if (mode == 2) reverse(a.begin(), a.end());
    watch.start();
    ResiduePaths p(a);
    watch.split();
    consume(p.count(0, LLONG_MAX));
    consume(p.count(1, q * 7));
}
