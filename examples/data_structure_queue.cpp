// 银河英雄传说（洛谷 P1196）。初始 30000 个单点队列，读操作数和操作。
// M x y 将 x 所在队列接到 y 所在队列后，C x y 输出相隔人数，异队为 -1。
#include <bits/stdc++.h>
using namespace std;

#define int long long

struct QueueDsu {
    struct Node {
        int p = -1, d = 0;
    };
    vector<Node> t;
    QueueDsu(int n) : t(n + 1) {}

    // find 返回根和相对根的位移，根的 d 单独记其队内位置。
    pair<int, int> find(int x) {
        auto& [p, d] = t[x];
        if (p < 0) return {x, 0};
        auto [r, v] = find(p);
        return {p = r, d += v};
    }
    bool append(int x, int y) {
        x = find(x).first;
        y = find(y).first;
        if (x == y) return false;
        t[x].d -= t[y].p;
        if (t[x].p < t[y].p) swap(x, y);
        t[y].p += t[x].p;
        t[x] = {y, t[x].d - t[y].d};
        return true;
    }
    int between(int x, int y) {
        auto [a, i] = find(x);
        auto [b, j] = find(y);
        return a == b ? max(0LL, abs(i - j) - 1) : -1;
    }
};

// 主程序
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int q;
    cin >> q;
    QueueDsu d(30000);
    while (q--) {
        char op;
        int x, y;
        cin >> op >> x >> y;
        if (op == 'M')
            d.append(x, y);
        else
            cout << d.between(x, y) << '\n';
    }
}
