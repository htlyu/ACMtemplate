void run(int mode) {
    int m = mode == 0 ? 30000 : mode == 1 ? 60000 : 8192;
    int n = mode == 0 ? 500000 : 1000000;
    int len = mode == 1 ? 14 : 10, sigma = mode == 0 ? 4 : mode == 1 ? 26 : 1;
    vector<string> p(m, string(len, 'a'));
    vector<int> w(m);
    for (int i = 0; i < m; ++i) {
        if (mode == 2)
            p[i].resize(i % 64, 'a');
        else
            for (char& c : p[i]) c += rng() % sigma;
        w[i] = (int)(rng() % 7) - 3;
    }
    if (mode == 2) p[0] = string(262145, 'a');
    p[m - 2] = p[0];
    p[m - 1].clear();
    string text(n, 'a');
    for (char& c : text) c += rng() % sigma;
    if (mode == 2) {
        for (int i = 300000; i < n; i += 4099) text[i] = 'b';
    } else {
        for (int i = 1; i < m - 2; i += 4) text.replace(i * (n / m), len, p[i]);
    }
    watch.start();
    AhoCorasick ac(p, w);
    watch.split();
    auto occurrences = ac.occurrences(text);
    consume(ac.total(text));
    watch.stop();
    consume(occurrences);
}
