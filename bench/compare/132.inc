void run(int mode) {
    int n = mode ? 500003 : 175007;
    string s(n, 'a');
    if (mode < 2)
        for (char& c : s) c += rng() % (mode ? 2 : 26);
    if (!mode) {
        string p = s.substr(0, 300);
        p += string(p.rbegin(), p.rend());
        s.replace(n - 2 * p.size(), 2 * p.size(), p + p);
    }
    watch.start();
    consume(longest_double_palindrome(s));
}
