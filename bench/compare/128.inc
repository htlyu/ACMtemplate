void run(int mode) {
    int n = mode == 1 ? 35000 : mode == 2 ? 1600 : 12000;
    int k = mode == 1 ? 15 : 12;
    vector<string> words(n);
    if (mode == 2) {
        for (int i = 0; i < n; ++i) words[i] = string(n - i, 'a') + "b";
        words.push_back("b" + string(262147, 'a'));
        words.push_back(string(262147, 'a'));
    } else {
        for (auto& s : words)
            while (ssize(s) < k) s += char('a' + rng() % (mode ? 26 : 4));
    }
    Trie t;
    for (auto& s : words) t.insert(s);
    watch.start();
    auto sam = generalized_sam(t);
    watch.split();
    consume(sam.distinct());
    auto occ = sam.occurrences();
    for (auto& s : words) {
        int u = 0;
        for (char c : s) u = sam.go(u, c - 'a');
        consume(occ[u]);
    }
}
