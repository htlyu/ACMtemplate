#ifndef ACM_GRAPH_STABLE_MATCHING
#define ACM_GRAPH_STABLE_MATCHING
// 稳定婚姻：a[i] 是男方 i 的名单，b[j] 是女方 j 的名单，喜欢的在前。
// 返回每个男方配到的女方，0 表示单身。
inline vector<int> stable_matching(const vector<vector<int>>& a,
                                   const vector<vector<int>>& b)
{
  int n = ssize(a) - 1, m = ssize(b) - 1;
  // rank[j][i] 是 i 在 j 的名单里排第几，数字越小越喜欢。
  // 单身（i = 0）和不在名单里的都记 n+1，比名单里的谁都差。
  vector<vector<int>> rank(m + 1, vector<int>(n + 1, n + 1));
  for (int j = 1; j <= m; ++j)
    for (int k = 1; k < ssize(b[j]); ++k) rank[j][b[j][k]] = k;
  // to[j] 是 j 现在的对象，asked[i] 是 i 已经问到名单的第几位。
  vector<int> to(m + 1), asked(n + 1), ans(n + 1);
  for (int i = 1; i <= n; ++i)
  {
    // x 是正在求婚的人。名单问完了还没人要，就单身。
    int x = i;
    while (x && asked[x] < ssize(a[x]) - 1)
    {
      ++asked[x];
      int j = a[x][asked[x]];
      // j 更喜欢 x 就换人，被甩的人变成 x，接着去求婚。
      // j 原来单身时换出来的是 0，这一轮结束。
      if (rank[j][x] < rank[j][to[j]]) swap(x, to[j]);
    }
  }
  for (int j = 1; j <= m; ++j)
    if (to[j]) ans[to[j]] = j;
  return ans;
}
#endif
