
void run(int mode) {
    int n = mode == 0   ? 1800003
            : mode == 1 ? 5000003
                        : 1700111,
        m = mode == 0   ? 0
            : mode == 1 ? 2500001
                        : 6300000;
    string s(n, 'a'), t(m, 'b');
    if (mode == 1) t.back() = 'a';
    if (mode == 2)
        for (int i = 0; i < n; i += 320) t[i] = 'a';
    watch.start();
#if BASELINE
    auto v = z_match(s, t);
#else
    auto v = z_function(s, t);
#endif
    watch.stop();
    consume(v);
}