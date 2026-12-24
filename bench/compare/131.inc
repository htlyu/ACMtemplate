void run(int mode) {
    int n = mode ? 900001 : 400003;
    string s(n, 'a');
    for (int i = 0; i < n; ++i) s[i] += mode == 2 ? 0 : mode ? i % 2 : rng() % 26;
    watch.start();
    PalindromeTree t(s);
    watch.split();
    consume(t.occurrences());
    for (auto& x : t.st) consume((int)x.suffixes);
    consume(t.last);
    consume(t.pop());
}
