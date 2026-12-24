void run(int mode) {
    int n = 2000003;
    string s(n, 'a'), p(4001, 'a');
    if (mode == 0) {
        for (int i = 1; i < n; i += 127) s[i] = 'b';
    } else if (mode == 1) {
        p.back() = 'b';
        for (int i = 4819; i < n; i += 6311) s[i] = 'b';
    } else {
        for (int i = 1, d = 2; i < n; i += ++d) s[i] = 'b';
    }
    watch.start();
#if BASELINE
    auto z = z_match(s, p);
#else
    auto z = z_function(s, p);
#endif
    watch.stop();
    consume(z);
}
