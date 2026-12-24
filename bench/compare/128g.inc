void run(int mode) {
    int n = mode == 1 ? 25000 : 10000, m = mode == 1 ? 12 : 9, sigma = mode == 0 ? 4 : 26;
    vector<string> words(n, string(m, 'a'));
    for (auto& s : words)
        for (char& c : s) c += rng() % sigma;
    if (mode == 2) {
        for (auto& s : words) s = string(16, 'a');
        words[0] = string(131073, 'a');
    }
    watch.start();
    Trie t;
    for (auto& s : words) t.insert(s);
    watch.split();
    auto sam = generalized_sam(t);
    auto occ = sam.occurrences();
    consume(sam.distinct());
    for (auto& s : words) {
        int u = 0;
        for (char c : s) u = sam.go(u, c - 'a');
        consume(occ[u]);
    }
}
