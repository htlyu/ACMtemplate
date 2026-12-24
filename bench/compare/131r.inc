void run(int mode) {
    int n = mode ? 400001 : 175003;
    string s(n, 'a'), edit(n, 'a');
    for (int i = 0; i < n; ++i) {
        s[i] += mode == 2 ? 0 : mode ? i % 2 : rng() % 26;
        edit[i] += mode == 2 ? 1 : mode ? (i + 1) % 2 : rng() % 26;
    }
    watch.start();
    PalindromeTree t(s, true);
    watch.split();
    for (char c : edit) {
        int p = t.append(c);
        consume(p);
        consume((int)t.st[p].suffixes);
        consume(t.pop());
    }
    consume(t.occurrences());
    while (t.pop()) consume(t.last);
}
