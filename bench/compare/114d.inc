void run(int mode) {
    int n = 2700001;
    string s(n, 'a'), t(n - 1, 'a');
    if (mode == 0) s.back() = t.back() = 'b';
    if (mode == 1) {
        s[0] = 'b';
        t.resize(n / 2);
    }
    if (mode == 2) {
        for (int i = 0; i < n; i += 33) s[i] = 'b';
        for (int i = 0; i < n - 1; i += 33) t[i] = 'b';
    }
    watch.start();
#if BASELINE
    auto p = z_match(s, t);
#else
    auto p = z_function(s, t);
#endif
    watch.stop();
    consume(p);
}