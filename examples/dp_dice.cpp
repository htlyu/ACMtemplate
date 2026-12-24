// 双六棋。读终点 n、最大步长 m 和 n+1 位棋盘，输出字典序最小的最短走法或 -1。
#include <bits/stdc++.h>
using namespace std;

#define int long long

// 逆推每一步取最左可达点，得到所有最短路中逐坐标最小的落点序列。
inline optional<vector<int>> dice_path(string_view board, int m) {
    if (board.empty() || board.back() != '0' || m < 0) return nullopt;
    vector<int> a;
    if (m) a.reserve((ssize(board) - 1) / m);
    for (int i = ssize(board) - 1; i;) {
        int j = max(0LL, i - m);
        while (board[j] != '0') ++j;
        if (i == j) return nullopt;
        a.push_back(i - j);
        i = j;
    }
    ranges::reverse(a);
    return a;
}

// 主程序
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    string s;
    cin >> n >> m >> s;
    auto path = dice_path(s, m);
    if (!path) return cout << "-1\n", 0;
    for (int i = 0; i < ssize(*path); ++i) {
        if (i) cout << ' ';
        cout << (*path)[i];
    }
    cout << '\n';
}
