void run(int mode) {
    int n = mode == 1 ? 5000000 : 1200000;
    vector<int> a(n + 1);
    for (auto& x : a) x = (int)rng();
    watch.start();
    consume(window_extreme(a, mode == 2 ? n : 127, false));
}