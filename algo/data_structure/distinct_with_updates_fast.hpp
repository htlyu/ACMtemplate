#ifndef ACM_DATA_STRUCTURE_MO_UPDATES_FAST
#define ACM_DATA_STRUCTURE_MO_UPDATES_FAST
namespace fast
{
// 带修改莫队：左右端点之外，再多一个会移动的时间。
// ops 每项是 Q、左端、右端，或者 R、位置、新值。
// add、del 收到的是值，get 返回当前区间的答案。
inline vector<int> mo_updates(vector<int> a, const vector<array<int, 3>>& ops, auto add,
                              auto del, auto get)
{
  int m = ranges::count(ops, 'Q', [](auto& o) { return o[0]; });
  // 没有询问就直接返回，免得下面除以 0。
  if (!m) return {};
  int n = ssize(a) - 1, u = ssize(ops) - m;
  // m 是询问数，u 是修改数，b 是块长，k 是块数。
  int b = max(n / sqrt(m), cbrt((double)n * n * u / m)) + 1, k = n / b + 1;
  // 每个桶对应一对左块和右块。桶里每项依次是：
  // 左端、右端、在它之前有几次修改、询问号。
  vector<vector<array<int, 4>>> row(k * k);
  vector<pair<int, int>> change;
  int id = 0;
  for (auto [op, x, y] : ops)
    if (op == 'Q')
    {
      int i = x / b, j = y / b;
      // 奇数左块把右块倒着排，右端点就能一去一回。
      row[i * k + (i % 2 ? k - 1 - j : j)].push_back({x, y, ssize(change), id});
      ++id;
    }
    else change.emplace_back(x, y);
  vector<int> ans(m);
  // 当前区间是 [l, r]，已经执行了前 t 次修改。
  int l = 1, r = 0, t = 0;
  // 执行或撤销第 i 次修改。交换后 v 存着旧值，再换一次就还原。
  auto apply = [&](int i)
  {
    auto& [p, v] = change[i];
    if (l <= p && p <= r)
    {
      del(a[p]);
      add(v);
    }
    swap(a[p], v);
  };
  bool rev = false;
  for (auto& q : row)
    if (!q.empty())
    {
      // 桶内本来按时间从早到晚，隔一个桶倒着走，时间也一去一回。
      if (rev) ranges::reverse(q);
      rev = !rev;
      for (auto [x, y, time, i] : q)
      {
        // 目标是区间 [x, y]，并且正好执行前 time 次修改。
        // 没有公共部分：全部删空，直接跳过去。
        if (x > r || y < l)
        {
          while (l <= r) del(a[l++]);
          l = x;
          r = x - 1;
        }
        // 先缩到公共部分，再改时间，最后扩展，能少做增删。
        while (l < x) del(a[l++]);
        while (r > y) del(a[r--]);
        while (t < time) apply(t++);
        while (t > time) apply(--t);
        while (l > x) add(a[--l]);
        while (r < y) add(a[++r]);
        ans[i] = get();
      }
    }
  return ans;
}
} // namespace fast
#endif

#ifndef ACM_DATA_STRUCTURE_DISTINCT_WITH_UPDATES_FAST
#define ACM_DATA_STRUCTURE_DISTINCT_WITH_UPDATES_FAST
namespace fast
{
// 带单点修改，求区间里有多少种不同的值。
inline vector<int> distinct_with_updates(vector<int> a, vector<array<int, 3>> ops)
{
  // p 收集所有值的地址，包括初值和每次改成的新值。
  vector<int*> p;
  for (int& x : a) p.push_back(&x);
  for (auto& [op, x, y] : ops)
    if (op != 'Q') p.push_back(&y);
  ranges::sort(p, {}, [](int* x) { return *x; });
  // 按值从小到大，顺着地址把原值换成编号，相同的值编号相同。
  // d 是当前编号，last 是上一个原值，ans 是种类数。
  int d = 0, last = 0, ans = 0;
  for (int* x : p)
  {
    d += *x != last;
    last = *x;
    *x = d;
  }
  vector<int> count(d + 1);
  // 个数从 0 变 1 时多一种值，从 1 变 0 时少一种。
  auto add = [&](int x) { ans += count[x]++ == 0; };
  auto del = [&](int x) { ans -= --count[x] == 0; };
  return mo_updates(move(a), ops, add, del, [&] { return ans; });
}
} // namespace fast
#endif
