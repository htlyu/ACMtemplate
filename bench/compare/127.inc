void run(int mode) {
    int n = mode == 1 ? 700001 : mode == 2 ? 500003 : 175003;
    string s(n, 'a'), t(2 * n, 'a');
    if (mode == 2) {
        s.assign(n, 'b');
        s[0] = 'a';
        s.back() = 'c';
        t.assign(2 * n, 'b');
        for (int i = n / 3; i < 2 * n; i += n / 3) t[i] = 'x';
    } else {
        for (char& c : s) c += rng() % (mode ? 26 : 4);
        for (char& c : t) c += rng() % (mode ? 26 : 5);
    }
    watch.start();
    SuffixAutomaton sam(s);
    watch.split();
    consume(sam.distinct());
    consume(sam.occurrences());
    consume(sam.matches(t));
}
