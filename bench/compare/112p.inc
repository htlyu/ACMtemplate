void run(int mode) {
    int n = mode == 1 ? 8000003 : 2000003;
    string s(n, 'a');
    if (mode != 2) {
        for (char& c : s) c = rng() % (mode ? 256 : 4);
    } else
        s.back() = 'b';
    watch.start();
    auto p = prefix_function(s);
    watch.stop();
    consume(p);
}
