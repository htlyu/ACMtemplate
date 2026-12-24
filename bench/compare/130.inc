void run(int mode) {
    int n = mode ? 2500003 : 500009;
    string s(n, 'a');
    for (char& c : s) c = (char)(mode == 2 ? 'a' : rng() % (mode ? 256 : 4));
    vector<array<int, 2>> ops(n);
    for (auto& [l, r] : ops) {
        l = rng() % (n + 1);
        r = min(n, l + (int)(rng() % 40));
    }
    watch.start();
    Manacher t(s);
    watch.split();
    for (int i = 0; i < n; ++i) {
        auto read = []<class T>(const T& a, int k) {
            if constexpr (requires { a.odd; })
                return pair<int, int>{a.odd[k], a.even[k]};
            else
                return pair<int, int>{(a.len[2 * k + 1] + 1) / 2, a.len[2 * k] / 2};
        };
        consume(read(t, i));
    }
    for (auto [l, r] : ops) consume(t.palindrome(l, r));
}
