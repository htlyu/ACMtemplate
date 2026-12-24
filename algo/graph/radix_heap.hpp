#ifndef ACM_GRAPH_RADIX_HEAP
#define ACM_GRAPH_RADIX_HEAP
// 非负距离单调出队，等距后进先出。点号从 1 起，每轮每点至多确定一次。
struct RadixHeap {
    vector<unsigned> b[241];
    vector<int>& d;
    vector<char> in;
    u64 last = 0;

    explicit RadixHeap(vector<int>& d) : d(d), in(d.size()) {
        if (d.size() > UINT32_MAX) throw length_error("RadixHeap");
    }
    void push(int v, int x) {
        in[v] = 1;
        d[v] = x;
        // 最高不同的 4 位组，按组的位置和新数字排序。因 x≥last，新数字必非零。
        int h = bit_width(last ^ x);
        int j = (h - 1) / 4;
        b[h ? 15 * j + ((x >> (4 * j)) & 15) : 0].push_back(v);
    }
    int pop() {
        for (int i = 1;;) {
            while (!b[0].empty()) {
                int v = b[0].back();
                b[0].pop_back();
                if (exchange(in[v], 0)) return v;
            }
            while (i < 241 && b[i].empty()) ++i;
            if (i == 241) return last = 0;
            // 逆扫只留最后一次入桶，再按原顺序下放。每点每层至多下放一次。
            last = LLONG_MAX;
            for (auto& v : b[i] | views::reverse) {
                if (exchange(in[v], 0))
                    last = min<u64>(last, d[v]);
                else
                    v = 0;
            }
            for (int v : b[i])
                if (v) push(v, d[v]);
            b[i].clear();
            if (b[i].capacity() > d.size() / 241) b[i] = vector<unsigned>();
        }
    }
};
#endif
