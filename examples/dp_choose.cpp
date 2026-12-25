// 读 n 组 (a,b)，依次输出选 1..n 项时 sum(a) - max(b) 的最大值。
#include <bits/stdc++.h>
using namespace std;

#define int long long

// 每件物品是 (a, b)。选 k 件的得分是 a 的和减去其中最大的 b。
// 对每个 k 求最高得分，存在 ans[k]。
inline vector<int> top_k_penalty(vector<pair<int, int>> a)
{
  int n = a.size();
  // 名次是按 a 从大到小的排名，t[i] 是第 i 名的 a。
  ranges::sort(a, greater<>(), &pair<int, int>::first);
  vector<int> t(n + 2), pre(n + 2), nxt(n + 2), ans(n + 1);
  // 记下 a 以后，把 pair 的第一项换成名次，省得再开数组。
  for (int i = 1; i <= n; i++) t[i] = a[i - 1].first, a[i - 1].first = i;
  // 按 b 从小到大排。b[i] 是第 i 件的罚分，id[i] 是它的名次。
  ranges::sort(a, {}, &pair<int, int>::second);
  vector<int> b(n + 1), id(n + 1);
  for (int i = 1; i <= n; i++) tie(id[i], b[i]) = a[i - 1];
  // 链表按名次串起留着的物品，0 是表头，n+1 是表尾。
  for (int i = 0; i <= n; i++) nxt[i] = i + 1, pre[i + 1] = i;
  // 现在留着 b 最小的前 len 件，选了其中 a 最大的 k 件。
  // s 是选中的 a 之和，p 是选中的最后一名。
  int len = n, k = 0, s = 0, p = 0;
  // 删掉第 len 件。它若被选中，就由 p 的后一名补上。
  auto del = [&]
  {
    int j = id[len];
    len--;
    nxt[pre[j]] = nxt[j], pre[nxt[j]] = pre[j];
    if (j <= p) p = nxt[p], s += t[p] - t[j];
  };
  // 加回第 len+1 件，恰好撤销上一次 del。
  auto add = [&]
  {
    len++;
    int j = id[len];
    nxt[pre[j]] = pre[nxt[j]] = j;
    if (j < p) s += t[j] - t[p], p = pre[p];
  };
  // 求选 l 到 r 件的答案，已知最优的 len 在 [lo, hi]。
  auto solve = [&](auto&& self, int l, int r, int lo, int hi) -> void
  {
    if (l > r) return;
    int m = (l + r) / 2, best = hi;
    // 先把 len 移到 hi，再把 k 移到 m。
    while (len < hi) add();
    while (k < m) k++, p = nxt[p], s += t[p];
    while (k > m) k--, s -= t[p], p = pre[p];
    // 换题改这里：calc 是留前 len 件、选 m 件的得分。
    auto calc = [&] { return s - b[len]; };
    ans[m] = calc();
    // len 从 hi 往短试，得分相同保留较长的。
    while (len > max(lo, m))
    {
      del();
      int x = calc();
      if (x > ans[m]) ans[m] = x, best = len;
    }
    // 件数更少时 len 不超过 best，件数更多时不短于 best。
    self(self, l, m - 1, lo, best);
    self(self, m + 1, r, best, hi);
  };
  solve(solve, 1, n, 1, n);
  return ans;
}

// 主程序
signed main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  int n;
  cin >> n;
  vector<pair<int, int>> items(n);
  for (auto& [a, b] : items) cin >> a >> b;
  auto ans = top_k_penalty(move(items));
  for (int i = 1; i <= n; ++i) cout << ans[i] << '\n';
}
