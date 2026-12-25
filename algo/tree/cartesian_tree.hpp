#ifndef ACM_TREE_CARTESIAN_TREE
#define ACM_TREE_CARTESIAN_TREE
// 大根笛卡尔树：每个区间的最大值当根，左右两边各自再建子树。
struct CartesianTree
{
  int root = 0;
  vector<int> left, right;
  explicit CartesianTree(const vector<int>& a) : left(a.size()), right(a.size())
  {
    // 栈里是从根一直往右孩子走的那条路，stk[1] 是根，stk[top] 最靠右。
    vector<int> stk(a.size());
    int top = 0;
    for (int i = 1; i < ssize(a); ++i)
    {
      // 比新值小的都弹出，last 是最后弹出的点，也是其中最靠上的。
      // 换题改这里：想要最小值当根，把小于号改成大于号。
      int last = 0;
      while (top && a[stk[top]] < a[i]) last = stk[top--];
      // 弹出的点连成一棵子树，整棵当 i 的左孩子。
      left[i] = last;
      // i 接到剩下的栈顶右边，栈空了 i 就是新的根。
      if (top) right[stk[top]] = i;
      else root = i;
      stk[++top] = i;
    }
  }
};
#endif
