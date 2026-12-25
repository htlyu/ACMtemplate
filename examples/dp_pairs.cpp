// 读 n、k 和数组，分为 k 个非空连续段，输出段内相等元素对总数的最小值。
#include <bits/stdc++.h>
using namespace std;

#define int long long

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

// 分成恰好 k 段，使各段内相等的数对总数最少。a[0] 是占位。
// 做法：不限段数，但每多分一段加价 price，再调 price 凑出 k 段。
inline optional<int> min_equal_pairs(const vector<int>& a, int k)
{
  int n = ssize(a) - 1;
  if (k == n) return 0;
  if (k < 1 || k > n) return nullopt;
  // 数值超出 0 到 n 时，先换成从 1 开始的小编号，才能当下标计数。
  vector<int> key;
  if (ranges::any_of(a | views::drop(1), [&](int x) { return x < 0 || x > n; }))
    key = Ranks(a).id;
  const auto& id = key.empty() ? a : key;
  vector<int> p(n + 1), f(n + 1), base(n + 1);
  // base[i] 是前 i 个数不切时的相等对数，这里先借 p 数出现次数。
  for (int i = 1; i <= n; i++) base[i] = base[i - 1] + p[id[i]]++;
  int all = base[n];
  if (k == 1 || !all) return all;
  // 第一个加价随便猜都对，猜得准只是少算几轮。
  // 分 lo 段的原价（不含加价）是 x，分 hi 段的原价是 y，k 在两者间。
  int lo = 1, hi = n, x = all, y = 0, price = all / k / k;
  for (;;)
  {
    // f[i] 是前 i 个数含加价的最小花费。p 改存最后一刀的位置：
    // 最后一段是第 p[i]+1 到 i 个数。
    // 第一段不加价，所以 f[0] 先减去一个 price 来抵消。
    ranges::fill(p, 0);
    f = base;
    f[0] = -price;
    // 用切点 a 到 b 更新 f[i]。窗口是第 l+1 到 r 个数，
    // c 数每个值出现几次，v 是窗口里的相等对数。
    // 它们写在方括号里，归 old 自己保存，mutable 表示允许改。
    auto old = [&, c = vector<int>(n + 1), l = 0LL, r = 0LL, v = 0LL](int i, int a,
                                                                      int b) mutable
    {
      int best = f[i] - price;
      // f 从左到右不减，f[a] 都不够小，后面的切点也没用。
      if (a > b || f[a] >= best) return;
      while (l > a) v += c[id[l--]]++;
      while (r < i) v += c[id[++r]]++;
      while (l < a) v -= --c[id[++l]];
      while (r > i) v -= --c[id[r--]];
      // 切点右移一格，窗口就去掉一个数。只在更小时更新，平局取最左。
      for (; a <= b && f[a] < best; ++a)
      {
        int q = f[a] + v;
        if (q < best) best = q, p[i] = a;
        v -= --c[id[++l]];
      }
      f[i] = best + price;
    };
    // 复制出第二个窗口。old 管 l 之前的切点，fresh 管新算出的切点。
    // 分开后，每个窗口在同一层里来回移动的总量才是 O(n)。
    auto fresh = old;
    auto rec = [&](auto&& self, int l, int r) -> void
    {
      if (l == r) return;
      int m = (l + r) / 2;
      // 进来时 f[r] 已试过小于 l 的切点。先让 m 也试完这些，
      // 算完左半后，再用切点 l 到 m 更新 r。
      old(m, max(1LL, p[l - 1]), p[r]);
      self(self, l, m);
      fresh(r, max(l, p[m]), m);
      self(self, m + 1, r);
    };
    rec(rec, 1, n);
    // 沿最后一刀往回走，数出分了 s 段，再减掉加价得到原价。
    int s = 0;
    for (int i = n; i; i = p[i]) ++s;
    int cost = f[n] - (s - 1) * price;
    if (s == k) return cost;
    if (s < k) lo = s, x = cost;
    else hi = s, y = cost;
    // 从 lo 段到 hi 段，平均每多一段省多少，就拿它当下一次的加价。
    // 加价没变，说明 k 段也同样最优，扣掉 k-1 份加价就是答案。
    int next_price = (x - y) / (hi - lo);
    if (price == next_price) return f[n] - (k - 1) * price;
    price = next_price;
  }
}

// 主程序
signed main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  int n, k;
  cin >> n >> k;
  vector<int> a(n + 1);
  for (int i = 1; i <= n; ++i) cin >> a[i];
  cout << min_equal_pairs(a, k).value_or(-1) << '\n';
}
