// 读 n、q、非负数组及 q 个闭区间，输出每个区间中 数值 × 出现次数 的最大值。
#include <bits/stdc++.h>
using namespace std;

#define int long long

// 回滚莫队：只会加入、不会直接删除时用。
// add(i, cur) 加入位置 i 并返回新答案，undo(i) 撤销最近一次加入。
inline auto rollback_mo(int n, const vector<pair<int, int>>& q, auto init, auto add,
                        auto undo)
{
  // m 是询问数，b 是块长，约 n/√m。m 加一是防止没有询问时除以 0。
  int m = q.size(), b = n / sqrt(m + 1) + 1;
  // block[k] 装左端在第 k 块的询问，每项是右端和询问号。
  vector<vector<pair<int, int>>> block(n / b + 1);
  for (int i = 0; i < m; ++i) block[q[i].first / b].emplace_back(q[i].second, i);
  vector<decltype(init)> ans(m);
  // mid 是当前块的最后一个位置。
  int mid = -1;
  for (auto& v : block)
  {
    // 块内按右端排序。
    ranges::sort(v);
    mid += b;
    int r = mid;
    // best 是块右边 [mid+1, r] 的答案，同块内 r 只增不减。
    auto best = init;
    for (auto [y, i] : v)
    {
      while (r < y) best = add(++r, best);
      // 左边这截 [x, ed] 临时加入，从右往左加，记下答案。
      int x = q[i].first, ed = min(y, mid);
      auto cur = best;
      for (int j = ed; j >= x; --j) cur = add(j, cur);
      ans[i] = cur;
      // 后加的先撤，所以从左往右撤。
      for (int j = x; j <= ed; ++j) undo(j);
    }
    // 这一块做完，把右边的也撤干净。
    while (r > mid) undo(r--);
  }
  return ans;
}

// 离散化：把很大的数换成 1, 2, 3, … 的名次，保持大小关系。
struct Ranks
{
  // value[k] 是第 k 小的不同值，id[i] 是 a[i] 的名次。
  vector<int> value, id;
  Ranks(const vector<int>& a) : value(a), id(a.size())
  {
    // p 是下标 1 到 n，按 a 的值从小到大排好。第 0 项占位，跳过。
    vector<int> order(a.size());
    iota(order.begin(), order.end(), 0LL);
    auto p = order | views::drop(1);
    ranges::sort(p, {}, [&](int i) { return a[i]; });
    // 从小到大扫，遇到新值名次加一。m 是当前名次。
    int m = 0;
    for (int i : p)
    {
      if (!m || value[m] != a[i]) value[++m] = a[i];
      id[i] = m;
    }
    // 只留下第 0 项和 m 个不同的值。
    value.resize(m + !a.empty());
  }
  int size() const { return ssize(value) - !value.empty(); }
};

// 每个询问区间内，值乘以它的出现次数，最大是多少。
inline vector<int> max_frequency_product(const vector<int>& a,
                                         const vector<pair<int, int>>& q)
{
  auto id = Ranks(a).id;
  // cnt[c] 是编号为 c 的值当前出现了几次。
  vector<int> cnt(a.size());
  // 换题改这里：加入位置 i 后，答案怎么变。
  auto add = [&](int i, int best)
  {
    int c = ++cnt[id[i]];
    return max(best, a[i] * c);
  };
  // 撤销只减次数，旧答案由 rollback_mo 保存。
  auto undo = [&](int i) { --cnt[id[i]]; };
  return rollback_mo(ssize(a) - 1, q, 0LL, add, undo);
}

// 主程序
signed main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  int n, q;
  cin >> n >> q;
  vector<int> a(n + 1);
  for (int i = 1; i <= n; ++i) cin >> a[i];
  vector<pair<int, int>> queries(q);
  for (auto& [l, r] : queries) cin >> l >> r;
  for (int x : max_frequency_product(a, queries)) cout << x << '\n';
}
