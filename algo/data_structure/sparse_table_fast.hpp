#ifndef ACM_DATA_STRUCTURE_SPARSE_TABLE_FAST
#define ACM_DATA_STRUCTURE_SPARSE_TABLE_FAST
namespace fast
{
// 稀疏表：数组不修改，O(1) 查询区间最值及其位置。
struct SparseTable
{
  vector<int> a;
  // st[k][i] 是从 i 开始、长 4^k 的段里最值的下标。
  // 用 32 位存，省内存也更快。
  vector<vector<uint32_t>> st;
  // 为 true 时求最小值，否则求最大值。
  bool minimum;

  SparseTable(vector<int> v = {}, bool minimum = false) : a(move(v)), minimum(minimum)
  {
    int n = ssize(a) - 1;
    st.emplace_back(a.size());
    // 长度为 1 的段，最值就是自己。
    iota(st[0].begin(), st[0].end(), 0U);
    // 四个长 d 的短段，拼成一个长 4d 的长段。
    for (int d = 1, k = 1; 4 * d <= n; d *= 4, ++k)
    {
      auto& t = st.emplace_back(n - 4 * d + 2);
      auto& p = st[k - 1];
      for (int i = 1; i < ssize(t); ++i)
        t[i] = better(better(p[i], p[i + d]), better(p[i + 2 * d], p[i + 3 * d]));
    }
  }

  // 比较 a[i] 和 a[j]，返回更优的那个下标。
  // 相等时返回 j，所以靠右的要放后面。
  int better(int i, int j) const
  {
    bool i_wins = minimum ? a[i] < a[j] : a[i] > a[j];
    return i_wins ? i : j;
  }
  int arg_query(int l, int r) const
  {
    // d 是不超过区间长度的最大的 4 的幂。
    int k = (bit_width((u64)(r - l + 1)) - 1) / 2, d = 1LL << (k * 2);
    auto& t = st[k];
    // r 改为最后一段的起点。左右各取两段，起点不越出区间。
    r -= d - 1;
    return better(better(t[l], t[min(l + d, r)]), better(t[max(l, r - d)], t[r]));
  }
  int query(int l, int r) const { return a[arg_query(l, r)]; }
};
} // namespace fast
#endif
