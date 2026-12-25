// 输入 n,q、正跳距数组与操作。0 i v 修改跳距，1 i 询问从 i 跳出数组的次数。
// 每步从 i 到 i+a[i]，下标从 1 开始。
#include <bits/stdc++.h>
using namespace std;

#define int long long

// 从 i 跳到 i+a[i]，边改跳距边查几步跳出数组。
// 把每个位置看成点，父亲是它跳到的位置，0 表示跳出。
struct JumpForest
{
  // 实链：一段连续跳跃的路线。每条实链用一棵伸展树存，
  // 叫辅助树，左边编号大，右边编号小。
  struct Node
  {
    // c 是左右孩子，rank 是左子树点数加 1。
    // p 为正：辅助树里的父亲。p 为负：本链末端跳到的点，取反用。
    // 用 32 位存，省内存也更快。
    int32_t c[2]{}, p = 0, rank = 1;
  };
  // 0 号点不是真的点，没有孩子时往它身上写，不影响结果。
  vector<Node> t;
  // 从 i 跳 v 格到哪里，跳出右端返回 0。
  int to(int i, int v) { return i + v < ssize(t) ? i + v : 0; }
  explicit JumpForest(const vector<int>& a) : t(a.size())
  {
    // 开始时每个点自成一条链。
    for (int i = 1; i < ssize(a); ++i) t[i].p = -to(i, a[i]);
  }
  // 把 x 往上转一层，从左到右的顺序不变。
  void rotate(int x)
  {
    // 比较编号就知道是哪边的孩子，b 是要换父亲的子树。
    int y = t[x].p, z = t[y].p, d = x < y, b = t[x].c[!d];
    if (z > 0) t[z].c[y < z] = x;
    t[x].p = z;
    t[y].p = x;
    t[b].p = y;
    t[y].c[d] = b;
    t[x].c[!d] = y;
    // x 从右边升上来，左边多了 y 那部分。反之 y 的左边少了 x 那部分。
    if (d) t[x].rank += t[y].rank;
    else t[y].rank -= t[x].rank;
  }
  // 把 x 转到辅助树的根。三点同向先转 y，否则先转 x。
  void splay(int x)
  {
    while (t[x].p > 0)
    {
      int y = t[x].p, z = t[y].p;
      if (z > 0) rotate((x < y) == (y < z) ? y : x);
      rotate(x);
    }
  }
  // 把 x 到出口的路线拼成一条实链。
  // 返回辅助树的根，以及路线上的点数，也就是步数。
  pair<int, int> access(int x)
  {
    int p = 0, steps = 0;
    for (int u = x; u; u = -t[u].p)
    {
      splay(u);
      // u 和它左边的点，正是这条链上从 u 往后要经过的点。
      steps += t[u].rank;
      // 右边换成刚处理完的链 p。原来的右块断开，用负数记住它跳到 u。
      int old = exchange(t[u].c[1], p);
      t[old].p = -u;
      t[p].p = u;
      p = u;
    }
    return {p, steps};
  }
  int jumps(int i) { return access(i).second; }
  // 把位置 i 的跳距改成 v。
  void set(int i, int v)
  {
    splay(i);
    auto& a = t[i];
    // 左块是 i 之后的旧路线。把它切下，末端跳到哪改由它来记。
    t[a.c[0]].p = a.p;
    // 新目标到出口的整条路线，直接当 i 的新左块。
    auto [root, steps] = access(to(i, v));
    t[root].p = i;
    a.c[0] = root;
    a.rank = steps + 1;
    a.p = 0;
  }
};

// 主程序
signed main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int n, q;
  cin >> n >> q;
  vector<int> a(n + 1);
  for (int i = 1; i <= n; ++i) cin >> a[i];
  JumpForest forest(a);
  while (q--)
  {
    int op, i, v;
    cin >> op >> i;
    if (op == 0)
    {
      cin >> v;
      forest.set(i, v);
    }
    else cout << forest.jumps(i) << '\n';
  }
}
