#ifndef ACM_STRING_PERSISTENT_TRIE
#define ACM_STRING_PERSISTENT_TRIE
struct PersistentTrie {
    // 版本号就是当前前缀的最近位置。只存与 x 异侧的最近版本，按高位到低位排列。
    struct Version {
        u64 x, split;
        unsigned first;
        int32_t cnt;
    };
    vector<Version> v{{}};
    vector<int32_t> tr;
    u64 mask;
    explicit PersistentTrie(int bits = 64, int capacity = 0) {
        assert(1 <= bits && bits <= 64 && capacity >= 0);
        if (capacity > INT32_MAX) throw length_error("PersistentTrie");
        mask = ~0ULL >> (64 - bits);
        tr.reserve(bits * capacity);
        v.reserve(capacity + 1);
    }
    int side(int r, u64 b) const {
        return tr[(int)v[r].first + popcount(v[r].split & -b) - 1];
    }
    void append(u64 x) {
        int r = ssize(v) - 1;
        if (r == INT32_MAX) throw length_error("PersistentTrie");
        x &= mask;
        if (v.back().x == x) {
            v.push_back(v.back());
            ++v.back().cnt;
            return;
        }
        unsigned first = tr.size();
        if (first != tr.size()) throw length_error("PersistentTrie");
        u64 split = 0, left = mask;

        while (r) {
            u64 b = bit_floor(x ^ v[r].x);
            // 比首次失配位高的分叉整段继承，失配位的异侧改指 r。
            u64 same = v[r].split & left;
            if (b) same &= -b - b;
            int k = (int)v[r].first + popcount(v[r].split & ~left);
            int n = popcount(same);
            split |= same | b;
            for (int i = 0; i < n; ++i) tr.push_back(tr[k + i]);
            if (!b) break;
            tr.push_back(r);
            r = v[r].split & b ? tr[k + n] : 0;
            left = b - 1;
        }
        v.push_back({x, split, first, v[r].cnt + 1});
    }

    int last(int i, u64 x, int l = 1) const {
        while (u64 b = bit_floor(v[i].x ^ x)) {
            if (!(v[i].split & b)) return 0;
            i = side(i, b);
            if (i < l) return 0;
        }
        return i;
    }
    int count(int l, int r, u64 x) const {
        if (l > r) return 0;
        x &= mask;
        int p = last(r, x, l);
        if (p < l) return 0;
        return v[p].cnt == 1 ? 1 : v[p].cnt - v[last(l - 1, x)].cnt;
    }
    optional<u64> max_xor(int l, int r, u64 x) const {
        if (l > r) return nullopt;
        u64 left = mask;
        // 当前版本的对应位已经相反时无需转向。
        while (u64 b = bit_floor(v[r].split & ~(v[r].x ^ x) & left)) {
            int q = side(r, b);
            if (q >= l) r = q;
            left = b - 1;
        }
        return (v[r].x ^ x) & mask;
    }
};
#endif
