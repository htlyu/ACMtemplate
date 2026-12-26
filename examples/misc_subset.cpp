// 读 n、容量 m 以及 n 个有符号重量，求总重量不超过 m 的子集个数。
#include <bits/stdc++.h>
using namespace std;

#define int long long

// 两张按和递增的 (和, 重数) 表。固定 a 只建一次。
struct SubsetSums
{
  vector<pair<int, int>> x, y;
  explicit SubsetSums(const vector<int>& a)
  {
    int n = ssize(a) - 1;
    // 列出 a[l..r] 的所有子集和，从小到大，每项是 (和, 有几种选法)。
    auto build = [&](int l, int r)
    {
      vector<pair<int, int>> v{{0, 1}}, t;
      for (int k = l; k <= r; ++k)
      {
        // v 是不选 a[k] 的和，每项加 a[k] 就是选它的和，两列都有序。
        // 像归并排序那样合成一列 t，和相同的并成一项。
        int m = v.size(), i = 0, j = 0;
        t.clear();
        t.reserve(2 * m);
        while (i < m || j < m)
        {
          pair<int, int> p;
          if (j == m || (i < m && v[i].first <= v[j].first + a[k])) p = v[i++];
          else p = {v[j].first + a[k], v[j].second}, ++j;
          if (!t.empty() && t.back().first == p.first) t.back().second += p.second;
          else t.push_back(p);
        }
        swap(v, t);
      }
      return v;
    };
    // 折半：左右两半各列一张表。
    x = build(1, n / 2), y = build(n / 2 + 1, n);
  }
  int count_leq(int limit) const
  {
    // 左半的和 s 从大到小看，c 是和为 s 的选法数。
    // 右半能配的只增不减，cnt 是右半目前能配的选法数。
    int ans = 0, cnt = 0, j = 0;
    for (auto [s, c] : x | views::reverse)
    {
      // 换题改这里：什么样的两半能配在一起。
      while (j < ssize(y) && s + y[j].first <= limit) cnt += y[j++].second;
      ans += c * cnt;
    }
    return ans;
  }
};
// 数出 a[1..n] 有多少个子集，元素和不超过 limit。含空集。
inline int count_subsets_leq(const vector<int>& a, int limit)
{
  return SubsetSums(a).count_leq(limit);
}

// 主程序
signed main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  int n, m;
  cin >> n >> m;
  vector<int> a(n + 1);
  for (int i = 1; i <= n; ++i) cin >> a[i];
  cout << count_subsets_leq(a, m) << '\n';
}
