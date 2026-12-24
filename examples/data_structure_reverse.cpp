// 输入 n,q 和 q 个区间 [l,r]，依次翻转初始排列 1..n，输出最终排列。
#include <bits/stdc++.h>
using namespace std;

#define int long long

struct SplaySequence {
    struct Node {
        int32_t c[2], size;
        bool rev;
        int value;
    };
    vector<Node> tr;
    int root;
    explicit SplaySequence(const vector<int>& a) : tr(max<int>(3, ssize(a) + 2)) {
        if (tr.size() > INT32_MAX + 1ULL) throw length_error("SplaySequence");
        int n = tr.size() - 1;
        // 中序第 i 点覆盖半径 lowbit(i)-1，末尾不完整时连左侧父亲。
        for (int i = 1; i <= n; ++i) {
            int k = i & -i;
            int p = (i & (2 * k)) || i + k > n ? i - k : i + k;
            tr[p].c[p < i] = i;
            tr[i].size = min(2 * k - 1, n - i + k);
            if (i > 1 && i < n) tr[i].value = a[i - 1];
        }
        root = tr[0].c[1];
    }
    int push(int p) {
        auto& t = tr[p];
        if (t.rev) {
            t.rev = false;
            swap(t.c[0], t.c[1]);
            for (int x : t.c) tr[x].rev ^= 1;
        }
        return tr[t.c[0]].size + 1;
    }
    int splay(int x, int k) {
        int rank = push(x), n = tr[x].size, tail[2]{};
        while (rank != k) {
            int d = k > rank, y = tr[x].c[d], b = push(y) + d * rank;
            if (d ? k > b : k < b) {
                tr[x].c[d] = tr[y].c[!d];
                tr[y].c[!d] = x;
                tr[y].size = exchange(tr[x].size, d ? b - 1 : tr[x].size - b);
                x = y;
                rank = b;
            }
            // 当前根挂到相反一侧，最终子树只含本段中在目标之前或之后的元素。
            tr[tail[d]].c[d] = x;
            tail[d] = x;
            tr[x].size = d ? k - 1 : tr[x].size - k;
            if (d) k -= rank;
            x = tr[x].c[d];
            rank = x == y ? b - d * rank : push(x);
        }
        for (int d : {0, 1}) {
            tr[tail[d]].c[d] = tr[x].c[!d];
            tr[x].c[!d] = tr[0].c[d];
        }
        tr[x].size = n;
        return x;
    }
    void reverse(int l, int r) {
        assert(1 <= l && l <= r && r + 2 < ssize(tr));
        root = splay(root, l);
        auto& y = tr[root].c[1];
        y = splay(y, r - l + 2);
        tr[tr[y].c[0]].rev ^= 1;
    }
    int at(int i) {
        assert(1 <= i && i + 2 < ssize(tr));
        root = splay(root, i + 1);
        return tr[root].value;
    }
    vector<int> values() {
        int p = root, n = ssize(tr) - 1, k = n;
        vector<int> a(n);
        // 输出从前写，待访问的点从后压栈。
        for (int i = 0; i < n; ++i) {
            while (p) {
                push(p);
                a[--k] = p;
                p = tr[p].c[0];
            }
            p = a[k++];
            a[i] = tr[p].value;
            p = tr[p].c[1];
        }
        a.pop_back();
        return a;
    }
};

// 主程序
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    vector<int> a(n + 1);
    iota(a.begin(), a.end(), 0LL);
    SplaySequence tree(a);
    while (q--) {
        int l, r;
        cin >> l >> r;
        tree.reverse(l, r);
    }
    a = tree.values();
    for (int i = 1; i <= n; ++i) cout << a[i] << (i == n ? '\n' : ' ');
}
