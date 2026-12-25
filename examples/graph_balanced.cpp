// 读偶数 n 与两张 n 阶权值表。每张表恰好选用 n/2 行，输出最大完美匹配权。
#include <bits/stdc++.h>
using namespace std;

#define int long long
const int inf = 4e18;

// 每行在 a、b 两张表中选一张计分，两张表各用 n/2 行。
// 求行列一一配对的最大总权。
inline int balanced_assignment(const vector<vector<int>>& a, const vector<vector<int>>& b)
{
  int n = max<int>(0, ssize(a) - 1);
  // type[x] 是第 x 行选的表，-1 未定，0 用 a，1 用 b。
  // prev 记增广路上的前一列，id 的前 h 项是还没走过的列。
  vector<int> type(n + 1, -1), prev(n + 1), id(n + 1);
  // d 先存两表最大值之差，后面改存增广时到各列的距离。
  vector<int> d(n + 1);
  iota(id.begin(), id.end(), 0LL);
  for (int i = 1; i <= n; ++i)
    d[i] = *ranges::max_element(a[i] | views::drop(1)) -
           *ranges::max_element(b[i] | views::drop(1));
  ranges::sort(d | views::drop(1));
  // t 是给 b 表每格加的补贴，取中位数，让约一半的行想选 b。
  // best 是已找到的最好答案，cap 是答案不可能超过的上限。
  int t = n ? (d[n / 2] + d[n / 2 + 1]) / 2 : 0, best = -inf, cap = inf;
  // 第 x 行配第 j 列的权值。未定的行取两表中较大的。
  auto w = [&](int x, int j)
  {
    int u = a[x][j], v = b[x][j] + t;
    return type[x] < 0 ? max(u, v) : type[x] ? v : u;
  };
  // row[j] 是第 j 列配的行，price[j] 是第 j 列的顶标（可看成价格）。
  // k 是未定的行里还要选 b 的行数。
  // col 为 0 时从头配对，否则只放开第 col 列的行，重配一次。
  auto dfs = [&](auto&& self, int col, int k, auto row, auto price) -> void
  {
    int start = 1;
    if (col) start = row[col], row[col] = 0;
    for (int i = start; i <= n; ++i)
    {
      // KM 增广：第 0 列临时放待配的行 i，找代价最小的增广路。
      row[0] = i;
      int u = 0, h = n, z;
      do
      {
        int x = row[u], at = 0;
        int base = u ? d[u] + w(x, u) - price[u] : 0;
        z = inf;
        for (int j = 1; j <= h; ++j)
        {
          int v = id[j];
          int r = base + price[v] - w(x, v);
          if (!u || r < d[v]) d[v] = r, prev[v] = u;
          if (d[v] < z || (d[v] == z && !row[v])) z = d[v], at = j;
        }
        // 取最近的列，换到未走过部分的末尾，以后不再扫描它。
        u = id[at];
        swap(id[at], id[h]);
        --h;
      } while (row[u]);
      // 调整走过的列的价格，再沿 prev 把路上的配对依次挪一列。
      for (int j = h + 2; j <= n; ++j) price[id[j]] += z - d[id[j]];
      while (u) row[u] = row[prev[u]], u = prev[u];
      if (col) break;
    }
    // hi 是先不管名额时的最大总权，也是这个分支的上限。
    // gap 存每个未定行选 b 比选 a 多赚多少，以及它在哪一列。
    int hi = 0;
    vector<pair<int, int>> gap;
    gap.reserve(n);
    for (int j = 1; j <= n; ++j)
    {
      int x = row[j];
      hi += w(x, j);
      if (type[x] < 0) gap.emplace_back(b[x][j] + t - a[x][j], j);
    }
    if (hi <= best) return;
    // 配对不变，让最想选 b 的 k 行选 b，得到合法总权 lo。
    // need 是还差几行选 b，为负表示多了几行。
    ranges::sort(gap, greater<>());
    int cnt = gap.size(), need = k, lo = hi;
    for (int i = 0; i < cnt; ++i)
    {
      int extra = gap[i].first;
      need -= extra > 0;
      // 被迫选了少赚的那张表，损失就是两张表的差。
      if ((i < k) != (extra > 0)) lo -= abs(extra);
    }
    best = max(best, lo);
    if (hi <= best || best >= cap) return;
    if (!col)
    {
      // 只在最外层做一次：求更紧的上限 cap。
      // change[u][v] 存 u 列的行换到 v 列的最小损失，和 b 行数的变化。
      vector change(n + 1, vector<pair<int, int>>(n + 1));
      auto color = [&](int x, int j) { return b[x][j] + t > a[x][j]; };
      // 上限一：每选一次 b 多算一份固定损失，合法方案共多算 k 份。
      // 再让各列各自挑损失最小的行，允许挑重，所以上限只会偏高。
      cap = hi + k * gap[k].first;
      // d[v] 在这里存第 v 列能挑到的最小损失。
      ranges::fill(d, inf);
      for (int u = 1; u <= n; ++u)
      {
        int x = row[u];
        for (int v = 1; v <= n; ++v)
        {
          int l = w(x, u) - a[x][v], r = w(x, u) - b[x][v] - t;
          d[v] = min(d[v], min(l, r + gap[k].first) + price[v] - price[u]);
          change[u][v] = {min(l, r), (l > r) - color(x, u)};
        }
      }
      for (int i = 1; i <= n; ++i) cap -= d[i];
      if (cap <= best) return;
      // 上限二：换配对就是沿若干个环换列，用 Floyd 求环的损失。
      // loss[c] 是让 b 行数增或减 c 的环的最小损失。
      vector<int> loss(2 * n, inf);
      for (int mid = 1; mid <= n; ++mid)
        for (int i = 1; i <= n; ++i)
          for (int j = 1; j <= n; ++j)
          {
            auto [loss1, c1] = change[i][mid];
            auto [loss2, c2] = change[mid][j];
            int sum = loss1 + loss2;
            if (sum < change[i][j].first) change[i][j] = {sum, c1 + c2};
            // 从 i 列经 mid 列换到 j 列，再换回 i 列，连成环。
            // 最后一步可以选 a 或选 b，y 是选 a 时 b 行数的变化。
            if (i > mid || j > mid) continue;
            int x = row[j], y = c1 + c2 - color(x, j);
            int u = sum + w(x, j);
            loss[abs(y)] = min(loss[abs(y)], u - a[x][i]);
            loss[abs(y + 1)] = min(loss[abs(y + 1)], u - b[x][i] - t);
          }
      // need 不是 mod 的倍数时，至少有一个环的变化也不是它的倍数，
      // 所以损失不会小于这类环里最小的那个。
      for (int mod = 2; mod <= 2 * n; ++mod)
        if (need % mod)
        {
          int step = inf;
          for (int j = 1; j < 2 * n; ++j)
            if (j % mod) step = min(step, loss[j]);
          cap = min(cap, hi - step);
        }
    }
    // c 为 1：gap 前 k+1 项都想选 b，其中必有一行要改选 a。
    // c 为 0：想选 b 的不够 k 行，前 k-1 项之外必有一行要改选 b。
    int c = k < cnt && gap[k].first > 0;
    for (int i = k - !c; i >= 0 && i < cnt && best < min(cap, hi); i += c ? -1 : 1)
    {
      // 枚举第一个改表的行，枚举过的行固定为它原来想选的表。
      int j = gap[i].second;
      type[row[j]] = !c;
      self(self, j, c ? i : k - 1, row, price);
      type[row[j]] = c;
    }
    // 还原成未定，交还给上一层。
    for (auto [v, j] : gap) type[row[j]] = -1;
  };
  dfs(dfs, 0, n / 2, vector<int>(n + 1), vector<int>(n + 1));
  // 扣掉 n/2 行 b 多拿的补贴。
  return best - t * (n / 2);
}

// 主程序
signed main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  int n;
  cin >> n;
  auto read = [&]
  {
    vector<vector<int>> w(n + 1, vector<int>(n + 1));
    for (int i = 1; i <= n; ++i)
      for (int j = 1; j <= n; ++j) cin >> w[i][j];
    return w;
  };
  auto a = read(), b = read();
  cout << balanced_assignment(a, b) << '\n';
}
