void run(int mode) {
    int n = mode == 1 ? 1000003 : 500000;
    string s(n, 'a');
    if (mode < 2) {
        for (char& c : s) c = rng() % (mode ? 256 : 4);
    } else if (mode == 3) {
        for (int i = 0; i < n; ++i) s[i] = "ababaac"[i % 7];
    } else if (mode == 4) {
        s.back() = 'b';
    } else if (mode == 5) {
        for (char& c : s) c = rng() % 256;
    } else if (mode == 6) {
        s.clear();
    }
    watch.start();
#if BASELINE
    auto order = SuffixArray::doubling(s);
#else
    auto order = suffix_array(s);
#endif
    watch.stop();
    consume(order);
}
