// 初始 n 天均为工作日，读 q 次 l r t。t 为 1 设为休息日，2 设为工作日。
// 每次修改后输出剩余工作日数（CF915E）。
#include <bits/stdc++.h>
using namespace std;

#define int long long
using u64 = unsigned long long;

// 超长的 0/1 数组：区间赋成 0 或 1，求区间内 1 的个数。
struct BinaryAssignTree
{
  // 只存翻转点，即与前一位不同的位置，第 0 位当作 0。
  // m 是分界，小于 m 的翻转点在左孩子 a，其余在右孩子 b。
  // s 是交错和：翻转点从小到大，按 加、减、加、减 算出的和。
  struct Node
  {
    int m, s, a, b;
  };
  // 孩子编号为正是节点下标，为 0 是空，为 -x 表示只有翻转点 x。
  vector<Node> tr{{}};
  // spare 是回收链的头，废弃节点借用 m 存下一个。
  int n, root, spare = 0;
  // 回收整棵子树时只挂上它的根，等根被重新使用时再回收两个孩子。
  void drop(int p)
  {
    if (p > 0) tr[p].m = exchange(spare, p);
  }
  explicit BinaryAssignTree(int n, int initial = 1) : n(n), root(-initial) {}
  // 取子树的交错和。为正表示有奇数个翻转点，否则有偶数个。
  int sign(int p) const { return p > 0 ? tr[p].s : -p; }
  // 拼接左右两段。左边有奇数个时，右边的正负号要全部反过来。
  int mix(int x, int y) const { return x > 0 ? x - y : x + y; }
  // 按 l 和 r 最高的不同二进制位分界，小于返回值的归左边。
  int split(int l, int r) const { return r & -bit_floor((u64)(l ^ r)); }
  void assign(int l, int r, int v)
  {
    // 只有 l 和 r+1 两处可能要留翻转点，l 到 e 之间原有的全部删掉。
    // r 等于 n 时后面没有位置，不用管 r+1。
    int e = min(r + 1, n);
    // u、w 是落在本段里的 l、r+1，0 表示不在本段。
    // d 为 1 表示本段之前那一位的原值与 v 不同。
    auto go = [&](auto&& self, int p, int u, int w, int d) -> int
    {
      // 本段完全夹在两个边界之间，翻转点全部删掉。
      if (!u && !w) return drop(p), 0;
      auto [m, s, a, b] = p > 0 ? tr[p] : Node{-p, -p, 0, 0};
      // 本节点管 [L,R]，由 m 最低位的 1 决定。单个翻转点只管自己。
      int L = m, R = m;
      if (p > 0) L = m & (m - 1), R = m | (m - 1);
      if (!p || (l <= L && R <= e))
      {
        // 原有翻转点全被覆盖。只看 l 和 r+1 两处还要不要翻转。
        // s > 0 说明原有奇数个，过完本段后原值反了一次。
        drop(a);
        drop(b);
        m = split(l, e);
        a = d ? -u : 0;
        b = (d ^ (s > 0)) ? -w : 0;
      }
      else
      {
        // 新边界若在原范围之外，就加一层，把原节点整个放到一边。
        m = split(min(L, u ? u : w), max(R, w ? w : u));
        if (R < m) a = exchange(p, 0), b = 0;
        if (L >= m) b = exchange(p, 0), a = 0;
        // 右边要用左边修改之前的奇偶，所以先算好。
        int right_d = d ^ (sign(a) > 0);
        if (l < m) a = self(self, a, u, w < m ? w : 0, d);
        if (e >= m) b = self(self, b, u >= m ? u : 0, w, right_d);
      }
      // 孩子不足两个时，不留本节点，直接返回剩下的那个。
      // 必须先清空本节点，否则复用它时会误收还在用的孩子。
      if (!a || !b)
      {
        if (p > 0) tr[p] = {}, drop(p);
        return a + b;
      }
      // 需要节点时先从回收链取，没有再新开。
      if (p <= 0 && spare)
      {
        p = spare;
        spare = tr[p].m;
        drop(tr[p].a);
        drop(tr[p].b);
      }
      if (p <= 0) p = tr.size(), tr.emplace_back();
      tr[p] = {m, mix(sign(a), sign(b)), a, b};
      return p;
    };
    root = go(go, root, l, r < n ? r + 1 : 0, v);
  }
  // 求位置不超过 x 的翻转点的交错和。
  int take(int p, int x) const
  {
    if (p <= 0) return -p <= x ? -p : 0;
    auto [m, s, a, b] = tr[p];
    if (x < m) return take(a, x);
    return mix(sign(a), take(b, x));
  }
  // 由交错和 s 得到前 x 位中 1 的个数。
  int prefix(int x) const
  {
    int s = x == n ? sign(root) : take(root, x);
    return s > 0 ? x - s + 1 : -s;
  }
  int total() const { return prefix(n); }
  int sum(int l, int r) const { return prefix(r) - prefix(l - 1); }
};

// 主程序
signed main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int n, q;
  cin >> n >> q;
  BinaryAssignTree tree(n);
  while (q--)
  {
    int l, r, t;
    cin >> l >> r >> t;
    tree.assign(l, r, t - 1);
    cout << tree.total() << '\n';
  }
}
