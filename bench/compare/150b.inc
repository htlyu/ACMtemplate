void run(int mode) {
    int n = mode == 0 ? 3000000 : mode == 1 ? 14000000 : 127;
    int count = mode == 2 ? 19000 : 1;
    vector<Sieve> tables;
    tables.reserve(count);
    watch.start();
    for (int i = 0; i < count; i++) tables.emplace_back(n);
    watch.stop();
    for (auto& s : tables) {
        consume(s.min_prime);
        consume(s.primes);
    }
}
