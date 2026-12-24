
void run(int mode) {
    int n = mode == 1 ? 1000000 : 240000;
    string s(n, 'a');
    if (mode != 2)
        for (char& c : s) c = rng() % 26 + 'a';
    watch.start();
    KmpAutomaton a;
    for (char c : s) consume(a.append(c));
    watch.split();
    if (mode == 2) {
        for (int i = 0; i < n; ++i) {
            a.pop();
            consume(a.append(i % 2 ? 'z' : 'a'));
        }
    } else {
        for (int i = 0; i < n; ++i) a.pop();
        for (char c : s) consume(a.append(c));
    }
    consume(a.query("zzzaa"));
}