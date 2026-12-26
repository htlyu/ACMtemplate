#ifndef ACM_DATA_STRUCTURE_MO
#define ACM_DATA_STRUCTURE_MO
// 普通莫队：重排询问，让当前区间每次只挪一小段。
// add、del 收到位置，get 收到询问号（从 0 起）。
// 顺序敏感时，左右端分别提供增删。答案类型默认 int。
template <class T = int>
vector<T> mo(int n, const vector<pair<int, int>>& q, auto add_l, auto add_r, auto del_l,
             auto del_r, auto get)
{
  // m 是询问数，b 是块长，约 n/√m。m 加一是防止没有询问时除以 0。
  int m = q.size(), b = n / sqrt(m + 1) + 1;
  // block[k] 装左端在第 k 块的询问，每项是右端和询问号。
  vector<vector<pair<int, int>>> block(n / b + 1);
  for (int i = 0; i < m; ++i)
  {
    auto [x, y] = q[i];
    int k = x / b;
    // 奇数块的右端取负，变成从大到小，右指针就能一去一回。
    block[k].emplace_back(k % 2 ? -y : y, i);
  }
  vector<T> ans(m);
  // 当前区间是 [l, r]，l > r 表示空。
  int l = 1, r = 0;
  for (auto& v : block)
  {
    // 块内按右端排序。下面的 _ 是排序用的右端，不再需要。
    ranges::sort(v);
    for (auto [_, i] : v)
    {
      auto [x, y] = q[i];
      // 先扩后缩，保证不会删掉还没加进来的位置。
      while (l > x) add_l(--l);
      while (r < y) add_r(++r);
      while (l < x) del_l(l++);
      while (r > y) del_r(r--);
      ans[i] = get(i);
    }
  }
  return ans;
}

// 无序统计保留原来的调用。
template <class T = int>
vector<T> mo(int n, const vector<pair<int, int>>& q, auto add, auto del, auto get)
{
  return mo<T>(n, q, ref(add), ref(add), ref(del), ref(del), ref(get));
}
#endif
