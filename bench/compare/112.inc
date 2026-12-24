void run(int mode) {
    int n = mode == 1 ? 8000003 : 2000003;
    int m = mode == 1 ? 1500001 : mode ? 262145 : 4097;
    string s(n, 'a'), t(m, 'a');
    if (mode != 2) {
        for (string* a : {&s, &t})
            for (char& c : *a) c = rng() % (mode ? 256 : 4);
        for (int i = 1; i + m <= n; i += 2 * m) s.replace(i, m, t);
    }
    watch.start();
    auto a = kmp(s, t);
    watch.stop();
    consume(a);
}
