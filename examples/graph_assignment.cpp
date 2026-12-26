// 最大权完美匹配。读两侧点数 n、边数 m 和 m 条边 (左点,右点,权)。
// 重边取最重。无解输出 Impossible，否则输出总权及右侧每个点匹配的左点。
#include <bits/stdc++.h>
using namespace std;

#define int long long
const int inf = 4e18;

// weight 是最大总权，right[j] 是与右边第 j 个点配对的左点。
struct Assignment
{
  int weight;
  vector<int> right;
};
// 左边 n 个点全部配对，右边 m 个点可空，求最大总权。行是左点，列是右点。
// w[i][j] 是左点 i 配右点 j 的权，不能配对就填 -inf。
inline optional<Assignment> maximum_assignment(const vector<vector<int>>& w)
{
  int n = max<int>(0, ssize(w) - 1);
  int m = n ? ssize(w[1]) - 1 : 0;
  if (n > m) return nullopt;
  // row[j] 是列 j 配的行，0 表示空。p[j] 是换到列 j 之前的那一列。
  // price[j] 是列 j 的标价，d[j] 是换到列 j 时总权至少要少多少。
  vector<int> row(m + 1), p(m + 1), id(m + 1), price(m + 1), d(m + 1);
  iota(id.begin(), id.end(), 0);
  int ans = 0;
  // 有空列时，列价从 0 开始。第一步损失可能为负，不能见 0 就停。
  if (n < m) d[0] = -inf;
  else
  {
    ranges::fill(price, -inf);
    // 标价先取每列最大值。标价总和就是总权的上限。
    for (int i = 1; i <= n; ++i)
      for (int j = 1; j <= n; ++j) price[j] = max(price[j], w[i][j]);
    for (int j = 1; j <= n; ++j)
    {
      // 这一列和谁都不能配对，无解。
      if (price[j] == -inf) return nullopt;
      ans += price[j];
    }
  }
  for (int i = 1; i <= n; ++i)
  {
    // 加入第 i 行，把它放在虚拟的第 0 列，再像最短路那样找空列。
    row[0] = i;
    // id 是列的排列：前 h 个是空列，k 之后是已确定距离的列。
    // y 是刚确定距离的列，z 是它的距离。
    int y = 0, k = m, h = m + 1 - i, z;
    while (true)
    {
      int x = row[y], at = 0;
      // 行 x 让出列 y 再换到列 j，总损失是 a + price[j] - w[x][j]。
      // 第 0 列是虚拟的，没有边要让出，a 为 0。
      int a = y ? d[y] + w[x][y] - price[y] : 0;
      z = inf;
      for (int t = 1; t <= k; ++t)
      {
        int j = id[t];
        int r = w[x][j] > -inf ? a + price[j] - w[x][j] : inf;
        if (!y || r < d[j]) d[j] = r, p[j] = y;
        if (d[j] < z)
        {
          z = d[j];
          at = t;
          // 空列的距离已等于当前最小值，不会再更小，提前停。
          // 不是空列就不能停，后面的列还没更新。
          if (t <= h && z == d[y]) break;
        }
      }
      // 剩下的列都换不到，无法全部配对。
      if (!at) return nullopt;
      y = id[at];
      // 换到了空列就找完了，把它移到空列那一段的末尾。
      // 下一行的 h 会小 1，它就不再算空列。
      if (at <= h)
      {
        swap(id[at], id[h]);
        break;
      }
      swap(id[at], id[k]);
      --k;
    }
    // 加入这一行，扣去损失 z。然后给已确定的列加价，供下一行使用。
    ans -= z;
    for (int t = k + 1; t <= m; ++t)
    {
      int j = id[t];
      price[j] += z - d[j];
    }
    // 沿 p 往回走，把每列的行依次挪到后一列。
    while (y) row[y] = row[p[y]], y = p[y];
  }
  row[0] = 0;
  return Assignment{ans, move(row)};
}

// 主程序
signed main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  int n, m;
  cin >> n >> m;
  vector<vector<int>> w(n + 1, vector<int>(n + 1, -inf));
  while (m--)
  {
    int x, y, weight;
    cin >> x >> y >> weight;
    w[x][y] = max(w[x][y], weight);
  }
  auto ans = maximum_assignment(w);
  if (!ans) return cout << "Impossible\n", 0;
  cout << ans->weight << '\n';
  for (int i = 1; i <= n; ++i)
  {
    if (i > 1) cout << ' ';
    cout << ans->right[i];
  }
  cout << '\n';
}
