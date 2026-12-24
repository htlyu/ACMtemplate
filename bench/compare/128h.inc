void run(int mode) {
    int n = mode == 2 ? 336 : mode == 1 ? 8000 : 4000;
    Trie t;
    t.tr.reserve(mode == 2 ? 2 * n * n + 2 * n : 4 * n + 1);
    auto add = [&](int u, char c, int w) {
        int v = t.tr.size(), x = c - 'a';
        auto& a = t.tr[u];
#if BASELINE
        a.next[x] = v;
#else
        if (a.to > 0) {
            t.row.emplace_back();
            t.row.back()[a.c - 'a'] = a.to;
            a.to = 1 - ssize(t.row);
        }
        if (a.to < 0)
            t.row[-a.to][x] = v;
        else
            a.c = c, a.to = v;
#endif
        t.tr.emplace_back();
        t.tr[v].pass = w;
        return v;
    };
    if (mode == 2) {
        t.tr[0].pass = n;
        int p = 0;
        for (int k = n; k > 0; --k) {
            if (k < n) p = add(p, 'x', k);
            int u = add(p, 'a', 1);
            for (int i = 0; i < k; ++i) u = add(u, 'x', 1);
            for (int i = 0; i < n; ++i) u = add(u, 'c', 1);
            t.tr[u].terminal = 1;
        }
    } else {
        int w = mode + 1;
        t.tr[0].pass = w * n;
        for (int i = 1; i <= n; ++i) add(i - 1, 'a', (n - i + 1) * w);
        for (int i = n; i > 0; --i) {
            int b = add(i, 'b', w);
            t.tr[add(b, 'c', 1)].terminal = 1;
            if (mode) t.tr[add(b, 'd', 1)].terminal = 1;
        }
    }
    watch.start();
    auto sam = generalized_sam(t);
    watch.split();
    auto cnt = sam.occurrences();
    consume(sam.distinct());
    consume(cnt[0]);
    for (int x = 0; x < 26; ++x) {
        int p = sam.go(0, x);
        consume(p ? cnt[p] : 0);
    }
    watch.stop();
    // 每条 Trie 边只重放一次，校验深层后缀转移，不依赖 SAM 的状态编号。
    auto step = [&](int u, char c, int expected) {
        int v = sam.go(u, c - 'a');
        assert(v && cnt[v] == expected);
        consume(cnt[v]);
        return v;
    };
    int p = 0;
    for (int k = n; k > 0; --k) {
        if (mode == 2) {
            if (k < n) p = step(p, 'x', (k + 1) * (k + 1));
            int u = step(p, 'a', k);
            for (int i = k; i; --i) u = step(u, 'x', i);
            for (int i = 0; i < n; ++i) u = step(u, 'c', 1);
        } else {
            p = step(p, 'a', (mode + 1) * k * (k + 1) / 2);
            int b = step(p, 'b', (mode + 1) * k);
            step(b, 'c', k);
            if (mode) step(b, 'd', k);
        }
    }
}
