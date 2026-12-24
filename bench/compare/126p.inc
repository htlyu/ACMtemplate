
void run(int mode) {
    int n = 4000000;
    string s(n, 'b');
    if (mode == 0)
        for (int i = 1; i < n; i += 2) s[i] = 'a';
    if (mode == 1)
        for (int i = 0; i < n; i += 99) s[i] = char(255);
    if (mode == 2) s[n / 2 - 1] = 'a';
    watch.start();
    consume(min_rotation(s));
}