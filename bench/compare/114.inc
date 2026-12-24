void run(int mode) {
    int n = mode == 1 ? 8000003 : 2000003;
    int m = mode == 1 ? 4000001 : 500003;
    string s(n, 'a'), t(m, 'a');
    if (mode != 2) {
        for (string* a : {&s, &t})
            for (char& c : *a) c = rng() % (mode ? 256 : 4);
        if (mode) s.replace(12345, m, t);
    } else
        t.back() = 'b';
    watch.start();
#if BASELINE
    auto z = z_match(s, t);
#else
    auto z = z_function(s, t);
#endif
    watch.stop();
    consume(z);
}
