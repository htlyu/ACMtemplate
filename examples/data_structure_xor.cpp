// 区间异或和（CF1074D）。读 q 次操作。1 l r x 记录异或和，2 l r 查询，未知为 -1。
// 参数均与上次答案异或后解码，初始答案为 0，-1 时改用 1。
#include <bits/stdc++.h>
using namespace std;

#define int long long

struct XorDsu {
    map<int, int> id;
    struct Node {
        int p = -1, d = 0;
    };
    vector<Node> t;

    pair<int, int> root(int i) {
        auto& [p, d] = t[i];
        if (p < 0) return {i, 0};
        auto [r, v] = root(p);
        return {p = r, d ^= v};
    }
    auto find(int x) {
        auto [it, fresh] = id.try_emplace(x, t.size());
        if (fresh) t.emplace_back();
        return root(it->second);
    }
    optional<int> difference(int x, int y) {
        auto [a, u] = find(x);
        auto [b, v] = find(y);
        if (a != b) return nullopt;
        return u ^ v;
    }
    bool unite(int x, int y, int w) {
        auto [a, u] = find(x);
        auto [b, v] = find(y);
        if (a == b) return (u ^ v) == w;
        if (t[a].p < t[b].p) swap(a, b);
        t[b].p += t[a].p;
        t[a] = {b, u ^ v ^ w};
        return true;
    }
};

// 主程序
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int q, last = 0;
    cin >> q;
    XorDsu d;
    while (q--) {
        int op, l, r;
        cin >> op >> l >> r;
        l ^= last;
        r ^= last;
        if (l > r) swap(l, r);
        if (op == 1) {
            int x;
            cin >> x;
            d.unite(l - 1, r, x ^ last);
        } else {
            auto ans = d.difference(l - 1, r);
            cout << ans.value_or(-1) << '\n';
            last = ans.value_or(1);
        }
    }
}
