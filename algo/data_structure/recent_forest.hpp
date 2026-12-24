#ifndef ACM_DATA_STRUCTURE_RECENT_FOREST
#define ACM_DATA_STRUCTURE_RECENT_FOREST
struct RecentForest {
    // w 是本块与父亲相接的边，low 的绝对值为块内最早间隙所属的孩子号。
    struct Node {
        int32_t c[2]{}, p = 0, low = 0, w = INT32_MAX;
    };
    vector<Node> t;
    int m, time = 0;
    RecentForest(int n, int m) : m(m) {
        if (n > INT32_MAX || m >= INT32_MAX) throw length_error("RecentForest");
        t.resize(n + 1);
    }
    void pull(int x) {
        auto better = [&](int a, int b) { return t[a].w < t[b].w ? a : b; };
        auto pick = [&](int p) { return better(p, abs(t[p].low)); };
        t[x].low = better(pick(t[x].c[0]), pick(t[x].c[1]));
    }
    void push(int x) {
        auto& a = t[x];
        if (a.low >= 0) return;
        a.low = -a.low;
        swap(a.c[0], a.c[1]);
        for (int u : a.c) t[u].low = -t[u].low;
    }
    void rotate(int x) {
        int y = t[x].p, z = t[y].p, d = t[y].c[1] == x, b = t[x].c[!d];
        if (z > 0) t[z].c[t[z].c[1] == y] = x;
        t[x].p = z;
        t[b].p = t[x].c[!d] = y;
        t[y].p = x;
        t[y].c[d] = b;
        swap(t[y].w, t[x].w);
        if (b) swap(t[y].w, t[b].w);
        pull(y);
    }
    void splay(int x) {
        // 伸展路径只需保留符号。即使原来是单点，也要能接住迟到的翻转。
        t[x].low = t[x].low < 0 ? -1 : 1;
        while (t[x].p > 0) {
            int y = t[x].p, z = t[y].p;
            if (z > 0) push(z);
            push(y);
            push(x);
            if (z > 0) rotate((t[y].c[1] == x) == (t[z].c[1] == y) ? y : x);
            rotate(x);
        }
        push(x);
    }
    int access(int x) {
        int p = 0;
        for (int u = x; u; u = -t[u].p) {
            splay(u);
            int v = exchange(t[u].c[1], p);
            t[v].p = -u;
            t[p].p = u;
            pull(u);
            p = u;
        }
        return p;
    }

    int add(int x, int y) {
        assert(time < m);
        ++time;
        if (x == y) return time;
        int a = access(x);
        t[a].low = -t[a].low;
        int b = access(y), old = 0, d = 0;
        if (a == b || t[a].p) {
            int e = t[b].low;
            old = t[e].w;
            b = t[e].p;
            splay(b);
            d = t[t[b].c[1]].w == old;
            a = exchange(t[b].c[d], 0);
            if (d) y = x;
        }
        splay(y);
        t[y].c[!d] = a;
        t[a].p = y;
        t[a].w = time;
        pull(y);
        return old;
    }
};
#endif
