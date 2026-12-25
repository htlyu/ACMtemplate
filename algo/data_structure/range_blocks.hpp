#ifndef ACM_DATA_STRUCTURE_RANGE_BLOCKS
#define ACM_DATA_STRUCTURE_RANGE_BLOCKS
// 分块：区间加一个数，数区间内有几个数严格小于 x。
struct RangeBlocks
{
  // n 是项数，b 是块长，约为根号 n。
  int n, b;
  // 第 i 项的真实值是 a[i] 加所在块的 tag。
  vector<int> a, tag;
  // s 存 (a[i], i)，每一块内从小到大排好，用来二分。
  // u、v 是归并时的临时数组。
  vector<pair<int, int>> s, u, v;

  // 块从 0 编号，第 k 块管第 L(k) 到 R(k) 项。
  int id(int i) const { return (i - 1) / b; }
  int L(int k) const { return k * b + 1; }
  int R(int k) const { return min(n, k * b + b); }

  explicit RangeBlocks(const vector<int>& w)
      : n(ssize(w) - 1), b(sqrt(n) + 1), a(w), tag(n / b + 1), s(n + 1), u(b), v(b)
  {
    for (int i = 1; i <= n; ++i) s[i] = {a[i], i};
    for (int k = 0; L(k) <= n; ++k) sort(s.begin() + L(k), s.begin() + R(k) + 1);
  }
  // 散块（只选中一部分的块）逐项加 x，再恢复块内的顺序。
  void add_part(int k, int l, int r, int x)
  {
    for (int i = l; i <= r; ++i) a[i] += x;
    // 选中的放进 u，没选中的放进 v，两列各自仍从小到大。
    int p = 0, q = 0;
    for (int j = L(k); j <= R(k); ++j)
    {
      auto [y, i] = s[j];
      if (l <= i && i <= r) u[p++] = {y + x, i};
      else v[q++] = {y, i};
    }
    merge(u.begin(), u.begin() + p, v.begin(), v.begin() + q, s.begin() + L(k));
  }
  // 换题改这里：散块怎么逐项数。标记不加到数上，从 x 里减掉。
  int ask_part(int k, int l, int r, int x) const
  {
    int res = 0;
    x -= tag[k];
    for (int i = l; i <= r; ++i) res += a[i] < x;
    return res;
  }
  // 换题改这里：整块怎么二分。
  // 下标至少是 1，所以第一个不小于 (x,0) 的位置前面都小于 x。
  int ask_all(int k, int x) const
  {
    auto first = s.begin() + L(k), last = s.begin() + R(k) + 1;
    return lower_bound(first, last, pair(x - tag[k], 0LL)) - first;
  }

  // 第 l 到 r 项都加上 x。两头当散块，中间的整块只改标记。
  void add(int l, int r, int x)
  {
    int p = id(l), q = id(r);
    if (p == q) return add_part(p, l, r, x);
    add_part(p, l, R(p), x);
    add_part(q, L(q), r, x);
    for (int k = p + 1; k < q; ++k) tag[k] += x;
  }
  // 数第 l 到 r 项里严格小于 x 的个数。
  int count_less(int l, int r, int x) const
  {
    int p = id(l), q = id(r);
    if (p == q) return ask_part(p, l, r, x);
    int res = ask_part(p, l, R(p), x) + ask_part(q, L(q), r, x);
    for (int k = p + 1; k < q; ++k) res += ask_all(k, x);
    return res;
  }
};
#endif
