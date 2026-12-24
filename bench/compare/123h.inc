void run(int mode) {
    int n = mode == 1 ? 1000003 : 500000;
    string s(n, 'a');
    if (mode != 2)
        for (char& c : s) c = rng() % (mode ? 256 : 4);
    watch.start();
#if BASELINE
    auto order = SuffixArray::doubling(s);
    watch.split();
    SuffixArray a(s, move(order));
    watch.stop();
    consume(a.rank);
    consume(a.height);
#else
    auto order = suffix_array(s);
    watch.split();
    vector<int> rank;
    auto height = kasai(s, rank, move(order));
    watch.stop();
    consume(rank);
    consume(height);
#endif
}
