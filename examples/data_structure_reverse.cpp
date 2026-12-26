// 输入 n,q 和 q 个区间 [l,r]，依次翻转初始排列 1..n，输出最终排列。
#include <bits/stdc++.h>
using namespace std;

#define int long long

// 伸展树存序列：翻转一段，按位置取值。
// 树上从左到右就是序列顺序，首尾各多放一个哨兵（占位的点）。
struct SplaySequence
{
  // ch 是左右孩子，siz 是子树点数，val 是这一项的值。
  // rev 表示整棵子树还欠一次翻转，本点也没翻。
  // 0 号点代表空，它的 ch 会临时借用，rev 没有意义。
  struct Node
  {
    // 用 32 位存，省内存也更快。
    int32_t ch[2], siz;
    bool rev;
    int val;
  };
  vector<Node> tr;
  int root;
  // a 里有第 0 项占位，加上两个哨兵，正好多要 2 个点。
  explicit SplaySequence(const vector<int>& a) : tr(max<int>(3, ssize(a) + 2))
  {
    // 1 号是左哨兵，last 号是右哨兵。
    int last = ssize(tr) - 1;
    // 直接算出每个点的父亲 p，建成一棵平衡的树。
    // k 是 i 最低位的 1，i 的子树左右两边各至多 k-1 个点。
    // 父亲是 i-k 或 i+k，看更高一位是不是 1。i+k 超出时改连 i-k。
    for (int i = 1; i <= last; ++i)
    {
      int k = i & -i;
      int p = (i & (2 * k)) || i + k > last ? i - k : i + k;
      tr[p].ch[p < i] = i;
      tr[i].siz = min(2 * k - 1, last - i + k);
      if (i > 1 && i < last) tr[i].val = a[i - 1];
    }
    root = tr[0].ch[1];
  }
  // 把欠着的翻转交给孩子，返回 p 在自己子树里排第几。
  int push(int p)
  {
    auto& t = tr[p];
    if (t.rev)
    {
      t.rev = false;
      swap(t.ch[0], t.ch[1]);
      for (int x : t.ch) tr[x].rev ^= 1;
    }
    return tr[t.ch[0]].siz + 1;
  }
  // 把 x 子树里的第 k 个点转到子树根，返回这个点。
  // 边往下走边拆：目标之前的点归左树，目标之后的点归右树。
  int splay(int x, int k)
  {
    // rank 是 x 的排名，total 是这棵子树的总点数。
    // 下一个点挂在 tail[1]（左树）或 tail[0]（右树）下面。
    int rank = push(x), total = tr[x].siz, tail[2]{};
    while (rank != k)
    {
      // d 为 1 往右走，为 0 往左走。b 是孩子 y 的排名。
      int d = k > rank, y = tr[x].ch[d], b = push(y) + d * rank;
      // 目标比 y 还远，先把 y 转到 x 上面，避免树一直很深。
      if (d ? k > b : k < b)
      {
        tr[x].ch[d] = tr[y].ch[!d];
        tr[y].ch[!d] = x;
        // y 接管 x 原来的整棵子树，x 只剩 y 让出来的那一侧。
        int all = tr[x].siz;
        tr[x].siz = d ? b - 1 : all - b;
        tr[y].siz = all;
        x = y;
        rank = b;
      }
      // 往右走说明 x 在目标之前，挂到左树，往左走则挂到右树。
      // 它最终的子树是剩下的点里目标之前（或之后）的全部，大小已知。
      tr[tail[d]].ch[d] = x;
      tail[d] = x;
      tr[x].siz = d ? k - 1 : tr[x].siz - k;
      if (d) k -= rank;
      x = tr[x].ch[d];
      // 刚才没转的话，新的 x 就是 y，它的排名 b 已经算好了。
      rank = x == y ? b - d * rank : push(x);
    }
    // 目标原来的孩子挂到两棵树的 tail 下，两棵树再当目标的孩子。
    // 0 号点临时存了两棵树的根。
    for (int d : {0, 1})
    {
      tr[tail[d]].ch[d] = tr[x].ch[!d];
      tr[x].ch[!d] = tr[0].ch[d];
    }
    tr[x].siz = total;
    return x;
  }
  // 翻转第 l 到 r 项。
  void reverse(int l, int r)
  {
    // 有左哨兵，第 l 项排第 l+1。先把它前一个点转到根，
    // 再把第 r+1 项转到右子树的根，它的左子树正好是要翻的一段。
    root = splay(root, l);
    auto& y = tr[root].ch[1];
    y = splay(y, r - l + 2);
    tr[tr[y].ch[0]].rev ^= 1;
  }
  // 第 i 项的值。取完要留在根上，否则反复走深处会变慢。
  int at(int i)
  {
    root = splay(root, i + 1);
    return tr[root].val;
  }
  // 按顺序导出整个序列，下标从 1 开始。
  vector<int> values()
  {
    // 一个数组两用：前面写答案，后面当栈，存还没输出的点。
    // 栈从右往左长，top 是栈顶的下标。
    int p = root, m = ssize(tr) - 1, top = m;
    vector<int> a(m);
    for (int i = 0; i < m; ++i)
    {
      while (p)
      {
        push(p);
        a[--top] = p;
        p = tr[p].ch[0];
      }
      p = a[top++];
      a[i] = tr[p].val;
      p = tr[p].ch[1];
    }
    // 去掉右哨兵。左哨兵留在 a[0] 占位。
    a.pop_back();
    return a;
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
  iota(a.begin(), a.end(), 0LL);
  SplaySequence tree(a);
  while (q--)
  {
    int l, r;
    cin >> l >> r;
    tree.reverse(l, r);
  }
  a = tree.values();
  for (int i = 1; i <= n; ++i) cout << a[i] << (i == n ? '\n' : ' ');
}
