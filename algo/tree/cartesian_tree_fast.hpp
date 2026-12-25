#ifndef ACM_TREE_CARTESIAN_TREE_FAST
#define ACM_TREE_CARTESIAN_TREE_FAST
namespace fast
{
// 大根笛卡尔树：每个区间的最大值当根，左右两边各自再建子树。
struct CartesianTree
{
  int root = 0;
  vector<int> left, right;
  explicit CartesianTree(const vector<int>& a) : left(a.size()), right(a.size())
  {
    // p 还在栈里时，right[p] 先借来存 p 下面那个栈元素。
    // child 是刚弹出的子树。弹出 p：把 child 接成 p 的右孩子，
    // p 成为新的 child，返回新栈顶。
    auto pop = [&](int p, int& child)
    {
      int below = exchange(right[p], child);
      child = p;
      return below;
    };
    for (int i = 1; i < ssize(a); ++i)
    {
      // 上一个下标一定在栈顶。
      int p = i - 1;
      // 比新值小的都弹出，它们连成的整棵子树成为 i 的左孩子。
      while (p && a[p] < a[i]) p = pop(p, left[i]);
      right[i] = p;
    }
    // 剩下的依次弹出接好，最后弹出的栈底就是根。
    for (int p = ssize(a) - 1; p > 0;) p = pop(p, root);
  }
};
} // namespace fast
#endif
