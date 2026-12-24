struct Counter : stringbuf {
    int syncs = 0;
    signed sync() override {
        ++syncs;
        return stringbuf::sync();
    }
};
void run(int mode) {
    int n = mode == 0 ? 47000 : mode == 1 ? 130000 : 18000;
    string input, expect;
    for (int i = 0; i < n; ++i) {
        int x = mode == 1 ? int64_t(rng()) : int64_t(rng() % 10000000);
        int y = rng() % 83;
        bool bad = mode == 2 && i % 4 == 0;
        input += bad ? "bad" : to_string(x) + " " + to_string(y);
        if (mode == 2) input += string(1300, ' ');
        input += '\n';
        expect += bad ? "!\n" : "? " + to_string(x) + " " + to_string(y) + "\n";
    }
    istringstream in(move(input));
    Counter b;
    ostream out(&b);
    watch.start();
    InteractiveIo io(in, out);
    for (int i = 0; i < n; ++i) {
        int x, y;
        if (io.read_line(x, y))
            io.send("?", x, y);
        else
            io.send("!");
    }
    watch.stop();
    assert(b.syncs == n && b.view() == expect);
    consume(b.view());
}
