void run(int mode) {
    int n = mode == 0 ? 2000000 : mode == 1 ? 12000000 : 524288;
    int q = mode == 0 ? 55000 : mode == 1 ? 127000 : 160000;
    vector<int> input(q);
    vector<pair<vector<int>, vector<int>>> answer(q);
    for (int i = 0; i < q; i++) {
        input[i] = 1 + rng() % n;
        if (mode == 2)
            input[i] = i % 3 == 0 ? 1 : i % 3 == 1 ? (1LL << (rng() % 20)) : 360360;
    }
    watch.start();
    Sieve s(n);
    watch.split();
    for (int i = 0; i < q; i++) {
        answer[i].first = s.factors(input[i]);
        answer[i].second = s.divisors(input[i]);
    }
    watch.stop();
    consume(s.min_prime);
    consume(s.primes);
    consume(answer);
}
