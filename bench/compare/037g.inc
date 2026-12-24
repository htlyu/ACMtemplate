void run(int mode) {
    int n = 310003, q = 240000;
    watch.start();
    HistoricalSum h(n);
    watch.split();
    for (int i = 0; i < q; ++i) {
        int p = i * 97243 % n + 1;
        if (mode == 0) {
            if (i % 8 == 0)
                h.add(p, n, i % 19213 - 9605);
            else if (i % 8 == 1)
                h.sample(1, n, i % 100);
            else
                consume(h.query(1, n));
        } else if (mode == 1) {
            if (i % 8 == 0)
                consume(h.query(p, p));
            else if (i % 8 == 1)
                h.sample(1, n, i % 100);
            else
                h.add(1, n, i % 19213 - 9605);
        } else {
            if (i % 8 == 0)
                h.add(1, n, i % 19213 - 9605);
            else if (i % 8 == 1)
                consume(h.query(p, n));
            else
                h.sample(1, n, i % 100);
        }
    }
    consume(h.query(1, n));
}
