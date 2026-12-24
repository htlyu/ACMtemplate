void run(int mode) {
    int n = mode == 1 ? 8000003 : 3000003;
    string s(n, 'a');
    if (mode != 2) {
        for (char& c : s) c = rng() % (mode ? 256 : 4);
    } else
        s[n - 2] = 'b';
    watch.start();
    consume(min_rotation(s));
}
