#ifndef ACM_DATA_STRUCTURE_MO_UPDATES
#define ACM_DATA_STRUCTURE_MO_UPDATES
// 带修改莫队：除了左右端点，再多一个会移动的时间。
// ops 每项是 Q、左端、右端，或者 R、位置、新值。
// add、del 收到的是值，get 返回当前区间的答案。
inline vector<int> mo_updates(vector<int> a, const vector<array<int, 3>>& ops, auto add,
                              auto del, auto get)
{
  // 一个询问：左端、右端、在它之前有几次修改、询问号。
  struct Query
  {
    int l, r, t, id;
  };
  vector<Query> q;
  // 每次修改的位置和新值。
  vector<pair<int, int>> change;
  for (auto [op, x, y] : ops)
    if (op == 'Q') q.push_back({x, y, ssize(change), ssize(q)});
    else change.emplace_back(x, y);
  // b 是块长。m 多加一，防止没有询问时除以 0。
  int n = ssize(a) - 1, m = ssize(q) + 1, u = change.size();
  int b = max(n / sqrt(m), cbrt((double)n * n * u / m)) + 1;
  // 先比左端的块，再比右端的块，最后比时间。
  // 取负表示从大到小，让右端和时间都一去一回，少走冤枉路。
  auto key = [&](const Query& x)
  {
    int i = x.l / b, j = x.r / b;
    return tuple{i, i % 2 ? -j : j, (i + j) % 2 ? -x.t : x.t};
  };
  ranges::sort(q, {}, key);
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
  vector<int> ans(q.size());
  for (auto [x, y, time, id] : q)
  {
    // 目标是区间 [x, y]，并且正好执行前 time 次修改。
    // 先扩后缩，保证不会删掉还没加进来的数。
    while (l > x) add(a[--l]);
    while (r < y) add(a[++r]);
    while (l < x) del(a[l++]);
    while (r > y) del(a[r--]);
    while (t < time) apply(t++);
    while (t > time) apply(--t);
    ans[id] = get();
  }
  return ans;
}
#endif
