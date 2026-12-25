#ifndef ACM_DP_TREE_KNAPSACK_FAST
#define ACM_DP_TREE_KNAPSACK_FAST
namespace fast
{
// 树上背包：选一个点就必须选它的父亲，求恰好选若干点的最大权和。
// f 是一叠首尾相接的表，每张表的值都包含祖先的权值。
inline vector<int> tree_knapsack(const vector<vector<int>>& g, const vector<int>& w,
                                 int k, int root = 1)
{
  int n = ssize(g) - 1;
  k = min(k, n);
  if (!k) return {0};
  vector<int> f{0};
  // 栈里是待办的事，up 是父表的起点，cap 是最多选几个点。
  // u 非零：处理点 u，x 是它的父亲。u 为零：把起点为 x 的表并进父表。
  vector<array<int, 4>> st{{root, 0, 0, k}};
  while (!st.empty())
  {
    auto [u, x, up, cap] = st.back();
    st.pop_back();
    if (u)
    {
      // me 是 u 的表的起点，第一格表示子树里只选 u。
      int me = ssize(f);
      f.push_back(f[up] + w[u]);
      // 父表只有一格时，子表接在后面就是答案，不用再合并。
      if (up && me != up + 1) st.push_back({0, me, up, cap + 1});
      if (cap <= 1) continue;
      // 叶子（或只够再选一个点的孩子）先放进表里，其余稍后处理。
      for (int v : g[u])
        if (v != x)
        {
          if (cap == 2 || g[v].size() == 1) f.push_back(f[me] + w[v]);
          else st.push_back({v, u, me, cap - 1});
        }
      // 这些点互不影响，取最大的几个累加。f[me] 重复算了，要减掉。
      if (ssize(f) > me + 2)
      {
        int end = me + min(cap, ssize(f) - me);
        partial_sort(f.begin() + me + 1, f.begin() + end, f.end(), greater<>());
        f.resize(end);
        for (int i = me + 2; i < end; i++) f[i] += f[i - 1] - f[me];
      }
    }
    else
    {
      // a 和 b 是父表、子表的长度。
      // 在子表前空出位置，让父表能变长，子表移到 down 开始。
      int a = x - up, b = ssize(f) - x, down = up + min(cap, a + b);
      f.insert(f.begin() + x, down - x, -inf);
      // 父表选 i 个，子表选 j 个。i 从大到小，旧值用完才会被盖掉。
      // 从根到父亲的权和 f[up] 两边都算过，减掉一次。
      for (int i = a; i; --i)
      {
        int e = f[up + i - 1] - f[up];
        for (int j = min(cap - i, b); j; --j)
          f[up + i + j - 1] = max(f[up + i + j - 1], e + f[down + j - 1]);
      }
      f.resize(down);
    }
  }
  return f;
}
} // namespace fast
#endif
