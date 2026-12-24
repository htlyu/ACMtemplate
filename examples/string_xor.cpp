// 读 q 次操作。+ x 插入，- x 删除一次（不存在则忽略），? x 输出与 x 异或的最大值。
// 初始集合为空，空集询问输出 -1。
#include <bits/stdc++.h>
using namespace std;

#define int long long
using u64 = unsigned long long;

struct XorTrie {
    // 叶子存键和负重数，分叉存 minimax 及 (左孩子 << 6 | 分叉位)。兄弟相邻。
    struct Node {
        u64 x;
        int c;
    };
    vector<Node> tr{{}, {}};
    u64 mask;
    int spare = 0;
    explicit XorTrie(int bits = 64) {
        assert(1 <= bits && bits <= 64);
        mask = ~0ULL >> (64 - bits);
    }
    u64 minimax(int p = 1) const { return tr[p].c > 0 ? tr[p].x : 0; }
    pair<int, int> find(u64 x, int* path = nullptr) const {
        int p = 1, h = 0;
        while (tr[p].c > 0) {
            if (path) path[h++] = p;
            int i = tr[p].c;
            p = (i >> 6) + ((x >> (i & 63)) & 1);
        }
        return {p, h};
    }
    // d 取 ±1。沿叶上溯至第一个比最高异位更高的分叉。
    bool add(u64 x, int d = 1) {
        assert(d == 1 || d == -1);
        int path[64];
        x &= mask;
        auto [p, h] = find(x, path);
        if (!tr[p].c || tr[p].x == x) {
            if (!tr[p].c && d < 0) return false;
            tr[p] = {x, tr[p].c - d};
            if (tr[p].c || !h) return true;
            int q = path[--h], i = tr[q].c >> 6;
            tr[q] = tr[p ^ 1];
            tr[i].c = exchange(spare, i);
        } else {
            if (d < 0) return false;
            u64 b = bit_floor(x ^ tr[p].x);
            while (h && tr[path[h - 1]].x < b) p = path[--h];
            if (!spare) {
                spare = tr.size();
                if (spare > (LLONG_MAX >> 6)) throw length_error("XorTrie");
                tr.resize(spare + 2);
            }
            int i = exchange(spare, tr[spare].c), j = i + bool(x & b);
            tr[j] = {x, -1};
            tr[j ^ 1] = tr[p];
            tr[p] = {b, (i << 6) | countr_zero(b)};
        }
        while (h) {
            auto& [s, c] = tr[path[--h]];
            int i = c >> 6;
            u64 v = (1ULL << (c & 63)) + min(minimax(i), minimax(i + 1));
            if (s == v) break;
            s = v;
        }
        return true;
    }
    int count(u64 x) const {
        auto a = tr[find(x).first];
        return a.x == (x & mask) ? -a.c : 0;
    }
    optional<u64> max_xor(u64 x) const {
        if (!tr[1].c) return nullopt;
        return (tr[find(~x).first].x ^ x) & mask;
    }
};

// 主程序
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    XorTrie trie;
    int q;
    cin >> q;
    while (q--) {
        char op;
        u64 x;
        cin >> op >> x;
        if (op == '+')
            trie.add(x);
        else if (op == '-')
            trie.add(x, -1);
        else {
            auto ans = trie.max_xor(x);
            if (ans)
                cout << *ans << '\n';
            else
                cout << "-1\n";
        }
    }
}
