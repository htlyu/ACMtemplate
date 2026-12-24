void run(int mode) {
    int m = mode == 0 ? 8191 : mode == 1 ? 32767 : 16384;
    int q = mode == 0 ? 4096 : 1024;
    int n = mode == 0 ? 20 : mode == 1 ? 30 : 100;
    int sigma = mode == 0 ? 4 : mode == 1 ? 26 : 1;
    vector<string> words(m, string(8, 'a')), text(q, string(n, 'a'));
    for (int i = 0; i < m; ++i) {
        if (mode == 2)
            words[i].resize(i % 5 + 1, 'a');
        else
            for (char& c : words[i]) c += rng() % sigma;
        if (i % 4 == 3) words[i] = words[i - 1];
    }
    if (mode == 2) words[0] = string(65536, 'a');
    for (auto& s : text)
        for (char& c : s) c += rng() % sigma;
    for (int i = 0; i < q; ++i) {
        if (mode == 2) {
            if (i & 1) text[i].assign(n, 'b');
        } else if (!(i & 1)) {
            text[i].replace(i % (n - 7), 8, words[2 * i + 1]);
        }
    }
    watch.start();
    DynamicAho a;
    for (int i = 0; i < m; ++i) a.add(move(words[i]), i % 4 == 3 ? -1 : 1);
    watch.split();
    for (auto& s : text) consume(a.total(s));
    watch.stop();
}
