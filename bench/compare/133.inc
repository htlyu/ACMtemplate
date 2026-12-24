void run(int mode) {
    int n = mode ? 300001 : 125003;
    int l = mode == 2 ? 3000003 : n, mod = mode ? LLONG_MAX : 1000000007;
    string s(n, 'a');
    for (int i = 0; i < n; ++i) s[i] += mode == 2 ? 0 : mode ? i % 2 : rng() % 26;
    watch.start();
    PalindromeScore a(l, mod);
    watch.split();
    for (char c : s) {
        a.append(c);
        consume(a.total);
    }
    for (int i = 0; i < n; ++i) {
        a.append('z');
        consume(a.total);
        a.pop();
    }
    while (a.pop()) consume(a.total);
}
