void run(int mode) {
    int n = mode == 1 ? 1000003 : 250000, q = 2 * n;
    string s(n, 'a');
    if (mode != 2)
        for (char& c : s) c = rng() % (mode ? 256 : 4);
    vector<pair<int, int>> queries(q);
    for (auto& [i, j] : queries) {
        i = rng() % (n + 1);
        j = rng() % (n + 1);
    }
    watch.start();
    SuffixLcp index(s);
    watch.split();
    for (auto [i, j] : queries) {
        consume(index.lcp(i, j));
        consume(index.compare(i, min(i + 100, n), j, min(j + 100, n)));
    }
}
