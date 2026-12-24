void run(int mode) {
    int n = mode == 0 ? 2000000 : mode == 1 ? 8000000 : 1000002;
    int p = mode == 0 ? 1000000007 : mode == 1 ? 998244353 : 1000003;
    watch.start();
    auto v = inverses(n, p);
    watch.stop();
    consume(v);
}
