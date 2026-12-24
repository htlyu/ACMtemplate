void run(int mode) {
    int n = mode == 1 ? 1000003 : 500000;
    string s(n, 'a');
    if (mode != 2)
        for (char& c : s) c = rng() % (mode ? 256 : 4);
    watch.start();
#if BASELINE
    auto order = SuffixArray::doubling(s);
#else
    auto order = suffix_array(s);
#endif
    watch.split();
    SuffixArray index(s, move(order));
    consume(index.distinct());
    watch.stop();
    consume(index.sa);
    consume(index.rank);
    consume(index.height);
}
