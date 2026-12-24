void run(int mode) {
    int n = mode ? 1000000 : 262142;
    string s;
    s.reserve(n);
    for (int i = 0; i < n / 2; ++i) {
        if (!mode)
            s += string(2, 'a' + countr_zero((u64)i + 1));
        else if (mode == 1)
            s += string(2, 'a' + rng() % 26);
        else
            s += i % 2 ? "ba" : "ab";
    }
    watch.start();
    consume(even_palindrome_partitions(s, LLONG_MAX));
}
