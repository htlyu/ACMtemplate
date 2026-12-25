#ifndef ACM_DATA_STRUCTURE_SPARSE_TABLE
#define ACM_DATA_STRUCTURE_SPARSE_TABLE
// 稀疏表：数组不修改，O(1) 查询区间最值及其位置。
struct SparseTable
{
  vector<int> a;
  // st[k][i] 是从 i 开始、长 2^k 的段里最值的下标。
  // 表有二十层左右，用 int32_t 省内存。
  vector<vector<int32_t>> st;
  // 为 true 时求最小值，否则求最大值。
  bool minimum;

  SparseTable(vector<int> v = {}, bool minimum = false) : a(move(v)), minimum(minimum)
  {
    int n = ssize(a) - 1;
    st.emplace_back(a.size());
    iota(st[0].begin(), st[0].end(), 0);
    // 两个长 d 的短段，拼成一个长 2d 的长段。
    for (int k = 1, d = 1; 2 * d <= n; ++k, d *= 2)
    {
      st.emplace_back(n - 2 * d + 2);
      for (int i = 1; i + 2 * d - 1 <= n; ++i)
        st[k][i] = better(st[k - 1][i], st[k - 1][i + d]);
    }
  }

  // 换题改这里：比较 a[i] 和 a[j]，返回更优的那个下标。
  // 相等时返回 j，所以靠右的要放后面。
  int better(int i, int j) const
  {
    bool i_wins = minimum ? a[i] < a[j] : a[i] > a[j];
    return i_wins ? i : j;
  }
  int arg_query(int l, int r) const
  {
    // 2^k 是不超过区间长度的最大的 2 的幂。
    int k = bit_width((u64)(r - l + 1)) - 1;
    // 一段从 l 开始，一段到 r 结束，重叠着盖满区间。
    return better(st[k][l], st[k][r - (1 << k) + 1]);
  }
  int query(int l, int r) const { return a[arg_query(l, r)]; }
};
#endif
