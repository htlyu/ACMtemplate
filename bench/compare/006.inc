void run(int mode) {
    int n = mode == 1 ? 400000 : 150000;
    if (mode == 3) {
        ErasableHeap s;
        watch.start();
        for (int i = 1; i <= 2 * n; ++i) s.push(i);
        for (int i = 2 * n; i > 0; --i) {
            s.erase(i);
            consume(s.size());
        }
        consume(s.top());
        return;
    }
    vector<int> a(n);
    for (auto& x : a) x = mode == 2 ? 0 : (int)rng();
    watch.start();
    ErasableHeap q;
    if (mode == 2) {
        q.push(LLONG_MAX);
        for (int x : a) {
            q.push(x);
            q.erase(x);
            consume(q.top());
        }
        consume(q.pop());
        consume(q.pop());
    } else {
        for (int x : a) q.push(x);
        for (int i = 0; i < n; i += 2) {
            q.erase(a[i]);
            consume(q.top());
        }
        while (q.size()) consume(q.pop());
        consume(q.top());
    }
}
