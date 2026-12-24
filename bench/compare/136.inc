void run(int mode) {
    int n = mode ? 1000000 : 250004;
    string s(n, 'a');
    for (char& c : s) c += mode == 2 ? 0 : rng() % (mode ? 2 : 26);
    watch.start();
    consume(even_palindrome_partitions(s, mode ? LLONG_MAX : 1000000007));
}
