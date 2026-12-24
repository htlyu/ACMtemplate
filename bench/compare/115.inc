void run(int mode) {
    int n = mode == 1 ? 75000 : 20000, m = mode == 1 ? 12 : 9, sigma = mode == 0 ? 4 : 26;
    vector<string> words(n, string(m, 'a'));
    for (auto& s : words)
        for (char& c : s) c += rng() % sigma;
    if (mode == 2) {
        for (auto& s : words) s = string(32, 'a');
        words[0] = string(524289, 'a');
    }
    words.back().clear();
    watch.start();
    Trie t;
    for (int i = 0; i < n; ++i) consume(t.insert(words[i], i % 7 - 2));
    watch.split();
    for (int k = 0; k < 3; ++k)
        for (const string& s : words) {
            consume(t.count(s));
            int v = t.find(string_view(s).substr(0, s.size() / 2));
            consume(t.tr[v].pass);
        }
}
