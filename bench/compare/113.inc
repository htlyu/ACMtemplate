void run(int mode) {
    int n = mode == 1 ? 1000000 : mode ? 262145 : 125000;
    int q = mode == 1 ? 100000 : mode ? 32768 : 30000;
    int m = mode == 1 ? 10 : mode ? 16 : 21;
    string s(n, 'z');
    vector<string> t(q, string(m, 'z'));
    if (mode != 2) {
        for (char& c : s) c = 'a' + rng() % (mode ? 26 : 4);
        for (auto& v : t)
            for (char& c : v) c = 'a' + rng() % (mode ? 26 : 4);
    } else {
        t[0].resize(1000000, 'z');
        t[0].back() = 'a';
    }
    watch.start();
    KmpAutomaton a(s);
    watch.split();
    for (int i = 0; i < q; ++i) {
        consume(a.query(t[i]));
        if (mode == 0) {
            if (i % 2 == 0)
                consume(a.append(t[i][0]));
            else
                a.pop();
        }
        if (mode == 2 && i) {
            for (char c : t[i]) consume(a.append(c));
            for (int j = 0; j < m; ++j) a.pop();
        }
    }
    consume(a.query("zzz"));
}
