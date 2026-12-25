#ifndef ACM_DATA_STRUCTURE_RANKS
#define ACM_DATA_STRUCTURE_RANKS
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
#endif
