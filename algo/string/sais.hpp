#ifndef ACM_STRING_SAIS
#define ACM_STRING_SAIS
// 后缀排序的主体。s 的每个值在 0 到 sigma-1 之间，递归时也用它。
vector<int> sais_order(const auto& s, int sigma)
{
  int n = s.size();
  if (!n) return {};
  // sa 是答案。start[c] 是首字符为 c 的那一段（桶）在 sa 里的起点，
  // start[c+1] 就是这一段的终点。key 存关键位置。
  vector<int> sa(n), start(sigma + 1), key;
  // type[i] 为 0：后缀 i 比后缀 i+1 大（大型）。非 0：比它小（小型）。
  // 为 2：小型，且左边相邻的是大型，叫关键位置。
  vector<char> type(n);
  key.reserve(n / 2);
  // 从右往左定类型，key 里的关键位置因此从大到小排。
  for (int i = n - 2; i >= 0; --i)
  {
    type[i] = s[i] == s[i + 1] ? type[i + 1] : s[i] < s[i + 1];
    if (!type[i] && type[i + 1])
    {
      type[i + 1] = 2;
      key.push_back(i + 1);
    }
  }
  for (int x : s) ++start[x + 1];
  partial_sum(start.begin(), start.end(), start.begin());
  // 由关键位置的先后，推出全部后缀的先后。
  // 扫到 0 就跳过：它要么是空位，要么是没有左邻的后缀 0。
  auto induce = [&]
  {
    // 先把关键位置从各桶的末尾往前放。
    auto p = start;
    for (int x : views::reverse(key)) sa[--p[s[x] + 1]] = x;
    // 从左往右扫到 x，若 x-1 是大型，就从它的桶头往后放。
    // 最后一个字符是大型，又没有右邻，所以最先放。
    p = start;
    sa[p[s[n - 1]]++] = n - 1;
    for (int x : sa)
      if (x && !type[x - 1]) sa[p[s[x - 1]]++] = x - 1;
    // 从右往左扫到 x，若 x-1 是小型，就从它的桶尾往前放。
    // 这会盖掉开头放的关键位置，换成推出来的次序。
    p = start;
    for (int x : views::reverse(sa))
      if (x && type[x - 1]) sa[--p[s[x - 1] + 1]] = x - 1;
  };
  induce();
  // 按刚推出的次序重新收集关键位置。
  int m = 0;
  for (int x : sa)
    if (type[x] == 2) key[m++] = x;
  // 次序和放进去时一样，再推一遍也不会变，直接返回。
  if (ranges::is_sorted(key, {}, [&](int x) { return pair{s[x], -x}; })) return sa;
  // 比较两个关键位置到各自下一个关键位置为止的片段是否相同。
  auto same = [&](int a, int b)
  {
    if (s[a] != s[b]) return false;
    while (++a < n && ++b < n && s[a] == s[b] && type[a] == type[b])
      if (type[a] == 2) return true;
    return false;
  };
  // 给片段按大小编号，相同的同号。编号借 sa 存放，k 是编号种数。
  int k = 0;
  for (int i = 0; i < m; ++i)
  {
    if (!i || !same(key[i - 1], key[i])) ++k;
    sa[key[i]] = k - 1;
  }
  // 有重号时片段分不出先后，把编号串成新串，递归排序。
  if (k < m)
  {
    for (int i = 1, j = 0; i < n; ++i)
      if (type[i] == 2)
      {
        // key 收编号，sa 前部改存对应的原位置。
        key[j] = sa[i];
        sa[j++] = i;
      }
    key = sais_order(key, k);
    // 短串里的下标换回原位置。
    for (int& x : key) x = sa[x];
  }
  // key 已是正确次序，清空 sa 后再推一遍。
  fill(sa.begin(), sa.end(), 0);
  induce();
  return sa;
}

// 对外入口：返回字节串的后缀排序，下标从 0 开始。
vector<int> sais(string_view s)
{
  return sais_order(span((const unsigned char*)s.data(), s.size()), 256);
}
#endif
