#ifndef ACM_DP_DICE_PATH
#define ACM_DP_DICE_PATH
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
#endif
