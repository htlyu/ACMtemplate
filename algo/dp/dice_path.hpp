#ifndef ACM_DP_DICE_PATH
#define ACM_DP_DICE_PATH
// 返回每步走几格：先求步数最少，再求字典序最小。
inline optional<vector<int>> dice_path(string_view board, int m)
{
  if (board.empty() || board.back() != '0' || m < 0) return nullopt;
  vector<int> a;
  // 至少要走这么多步，先留好空间。
  if (m) a.reserve((ssize(board) - 1) / m);
  // 从终点往回走，i 是当前位置。
  for (int i = ssize(board) - 1; i;)
  {
    // 找一步之内能到的最左可停格 j，跳过禁停格。
    int j = max(0LL, i - m);
    while (board[j] != '0') ++j;
    // 左边 m 格内没有可停的格子，走不通。
    if (i == j) return nullopt;
    a.push_back(i - j);
    i = j;
  }
  // 步长是倒着记下来的，翻转成从起点出发的顺序。
  ranges::reverse(a);
  return a;
}
#endif
