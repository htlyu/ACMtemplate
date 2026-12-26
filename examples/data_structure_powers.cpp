// 输入 n,q、数组和操作，位置从 1 开始。I p v 在 p 前插入（长度加一为末尾），
// D p 删除，R p v 赋值。Q l r k 求区间内 a[i]*(i-l+1)^k 之和。
// 0≤k≤10，保证全部十阶以内的中间结果在 i128 内。
#include <bits/stdc++.h>
using namespace std;

#define int long long
using u64 = unsigned long long;
using i128 = __int128_t;
const int inf = 4e18;

// 用随机平衡的二叉树存序列，中序遍历（左、根、右）就是序列顺序。
// K 是求和时位置权重的最高次数，区间加和翻转只有 K=0 能用。
// Sum 为加权和的返回类型，默认 int，需要大整数时指定 i128。
template <int K = 0, class Sum = int> struct SequenceTreap
{
  // 加权和只涉及加减乘，未取模时用无符号数保留低位，避免中间抵消前溢出。
  using U = make_unsigned_t<Sum>;
  // ls、rs 是左右孩子，fa 是父亲，siz 是子树点数，删掉的点 siz 为 0。
  // pri 是随机优先级，大的在上。val 是本项的值，mx 是子树最大值。
  // add、rev 是懒标记：本点已改好，两个孩子还欠着加 add、欠着翻转。
  // s[k] 是子树内 值×位置ᵏ 的和，位置在子树内从 1 数。
  struct Node
  {
    int ls, rs, fa, siz, pri, val, mx, add, rev;
    array<U, K + 1> s;
  };
  // 编号 0 是空点，最大值为负无穷。
  vector<Node> tr{{.mx = -inf}};
  int root = 0, mod;
  mt19937_64 rng;
  // C[i][j] 是组合数，从 i 个里选 j 个的方案数。
  int C[K + 1][K + 1]{};
  explicit SequenceTreap(
      const vector<int>& a = {}, int mod = 0,
      u64 seed = chrono::steady_clock::now().time_since_epoch().count())
      : mod(mod), rng(seed)
  {
    for (int i = 0; i <= K; ++i)
    {
      C[i][0] = 1;
      for (int j = 1; j <= i; ++j) C[i][j] = C[i - 1][j - 1] + C[i - 1][j];
    }
    tr.reserve(a.size() + 1);
    // 线性建树。栈里是最右边的一条链，优先级从栈底到栈顶变小。
    vector<int> stk;
    for (int i = 1; i < ssize(a); ++i)
    {
      make(a[i]);
      // 优先级比新点小的都弹出，最后弹出的成为新点的左孩子。
      while (!stk.empty() && tr[stk.back()].pri < tr[i].pri)
      {
        tr[i].ls = stk.back();
        pull(stk.back());
        stk.pop_back();
      }
      if (!stk.empty()) tr[stk.back()].rs = i;
      stk.push_back(i);
    }
    if (!stk.empty()) root = stk[0];
    for (; !stk.empty(); stk.pop_back()) pull(stk.back());
  }
  int size() const { return tr[root].siz; }
  // mod 为 0 表示不取模。x 为负时结果也可能是负的，返回答案前再补正。
  U norm(U x) const { return mod ? (Sum)x % mod : x; }
  // 新建一个点，返回编号。
  int make(int v)
  {
    tr.push_back({.pri = (int)rng(), .val = v});
    pull(tr.size() - 1);
    return tr.size() - 1;
  }
  // 子树 p 整体后移 d 位，即位置 j 变成 d+j，求新的 k 次和。
  // v 是紧挨在 p 前面那一项的值，它的位置是 d，会一起算进去。
  // 用二项式定理展开 (d+j)ᵏ：每轮先把已有的乘 d，再加下一项。
  U shift(int p, int d, int k, int v = 0) const
  {
    U ans = norm(tr[p].s[0] + v);
    for (int i = 1; i <= k; ++i) ans = norm(ans * d + C[k][i] * tr[p].s[i]);
    return ans;
  }
  // 换题改这里：用两个孩子重算 p 存的东西。
  void pull(int p)
  {
    int l = tr[p].ls, r = tr[p].rs;
    tr[l].fa = tr[r].fa = p;
    tr[p].siz = tr[l].siz + tr[r].siz + 1;
    tr[p].mx = max({tr[l].mx, tr[r].mx, tr[p].val});
    for (int k = 0; k <= K; ++k)
      tr[p].s[k] = norm(tr[l].s[k] + shift(r, tr[l].siz + 1, k, tr[p].val));
  }
  // 换题改这里：整棵子树 p 加 v，rev 为 1 时再翻转，孩子先欠着。
  void apply(int p, int v, int rev)
  {
    if (!p) return;
    tr[p].val += v;
    tr[p].mx += v;
    // v 可能攒了很多次加法，先取模再乘，免得溢出。
    tr[p].s[0] = norm(tr[p].s[0] + norm(v) * tr[p].siz);
    tr[p].add += v;
    if (rev)
    {
      swap(tr[p].ls, tr[p].rs);
      tr[p].rev ^= 1;
    }
  }
  // 把欠着的标记交给两个孩子，往下走之前调用。
  void push(int p)
  {
    if (!tr[p].add && !tr[p].rev) return;
    apply(tr[p].ls, tr[p].add, tr[p].rev);
    apply(tr[p].rs, tr[p].add, tr[p].rev);
    tr[p].add = tr[p].rev = 0;
  }
  // 把子树 p 拆成两棵：前 k 项归 a，其余归 b。
  void split(int p, int k, int& a, int& b)
  {
    // 有一边一项都没有，就不用往下拆：k 为 0 全归 b，否则全归 a。
    if (!k || k == tr[p].siz)
    {
      a = k ? p : 0;
      b = k ? 0 : p;
      return;
    }
    push(p);
    int m = tr[tr[p].ls].siz + 1;
    if (m <= k)
    {
      a = p;
      split(tr[p].rs, k - m, tr[p].rs, b);
    }
    else
    {
      b = p;
      split(tr[p].ls, k, a, tr[p].ls);
    }
    pull(p);
  }
  // 把 b 整段接到 a 后面，优先级大的当根，返回新根。
  int merge(int a, int b)
  {
    if (!a || !b) return a ? a : b;
    int p = tr[a].pri > tr[b].pri ? a : b;
    push(p);
    if (p == a) tr[p].rs = merge(tr[p].rs, b);
    else tr[p].ls = merge(a, tr[p].ls);
    pull(p);
    return p;
  }
  // 编号为 p 的项现在排第几，已删除返回 0。
  int position(int p) const
  {
    if (!tr[p].siz) return 0;
    // k 是它在子树 p 里排第几，一路往上走到根。
    int k = tr[tr[p].ls].siz + 1;
    while (p != root)
    {
      int f = tr[p].fa;
      // 父亲欠着翻转，第 k 个就变成倒数第 k 个。
      if (tr[f].rev) k = tr[p].siz + 1 - k;
      // p 是右孩子，前面还有父亲和父亲的左子树。
      if (tr[f].rs == p) k += tr[tr[f].ls].siz + 1;
      p = f;
    }
    return k;
  }
  // 以下位置都从 1 开始。insert 让新项排在第 i，返回它的编号。
  int insert(int i, int v)
  {
    int p = make(v), a, b;
    split(root, i - 1, a, b);
    root = merge(merge(a, p), b);
    return p;
  }
  // 删除第 i 项：拆成三段，不接中间那段。
  void erase(int i)
  {
    int a, b, c;
    split(root, i - 1, a, b);
    split(b, 1, b, c);
    tr[b].siz = 0;
    root = merge(a, c);
  }
  // 区间修改：拆成三段，给中间的 b 打标记，再按原顺序接回。
  void update(int l, int r, int v, int rev)
  {
    int a, b, c;
    split(root, l - 1, a, b);
    split(b, r - l + 1, b, c);
    apply(b, v, rev);
    root = merge(merge(a, b), c);
  }
  // 末尾的 requires 表示 K 等于 0 时才有这个函数。
  void add(int l, int r, int v)
    requires(K == 0)
  {
    update(l, r, v, 0);
  }
  void reverse(int l, int r)
    requires(K == 0)
  {
    update(l, r, 0, 1);
  }
  // 把子树 p 的第 i 项改成 v，沿路重算。
  void set(int p, int i, int v)
  {
    push(p);
    int m = tr[tr[p].ls].siz + 1;
    if (i == m) tr[p].val = v;
    else if (i < m) set(tr[p].ls, i, v);
    else set(tr[p].rs, i - m, v);
    pull(p);
  }
  void set(int i, int v) { set(root, i, v); }
  // 查询和线段树一样：整棵子树在区间里就直接用，否则分到两边。
  // l、r 是子树 p 内的位置，走进右子树时减去 m，可以变成负数。
  int maximum(int p, int l, int r)
  {
    if (!p || r < 1 || tr[p].siz < l) return -inf;
    if (l <= 1 && tr[p].siz <= r) return tr[p].mx;
    push(p);
    int m = tr[tr[p].ls].siz + 1;
    int ans = max(maximum(tr[p].ls, l, r), maximum(tr[p].rs, l - m, r - m));
    if (l <= m && m <= r) ans = max(ans, tr[p].val);
    return ans;
  }
  int maximum(int l, int r) { return maximum(root, l, r); }
  int at(int i) { return maximum(i, i); }
  // 子树 p 的第 j 项在询问里排第 j-l+1，所以整棵子树后移 1-l 位。
  U weighted_sum(int p, int l, int r, int k)
  {
    if (!p || r < 1 || tr[p].siz < l) return 0;
    if (l <= 1 && tr[p].siz <= r) return shift(p, 1 - l, k);
    push(p);
    int m = tr[tr[p].ls].siz + 1;
    U ans = weighted_sum(tr[p].ls, l, r, k) + weighted_sum(tr[p].rs, l - m, r - m, k);
    // 0 是空点，只算当前根这一项，它排第 m-l+1。
    if (l <= m && m <= r) ans += shift(0, m - l + 1, k, tr[p].val);
    return norm(ans);
  }
  // 区间内第 1、2、3 项依次乘 1ᵏ、2ᵏ、3ᵏ，再求和。
  Sum weighted_sum(int l, int r, int k = 0)
  {
    Sum ans = weighted_sum(root, l, r, k);
    return mod && ans < 0 ? ans + mod : ans;
  }
};

// 把 128 位整数变成十进制字符串，负数也可以。
inline string to_decimal(i128 x)
{
  const int b = 1e18;
  // 从 s 的末尾往前填，s[p] 是已填部分的第一个字符。
  char s[60];
  int p = 60;
  // long long 还装不下，就切下最低 18 位。余数可能是负数，取绝对值。
  // 加 b 能保住前导零，开头多出来的 1 落在 s[p-1]，不会用到。
  while (x != (int)x)
  {
    to_chars(s + p - 19, s + p, b + abs((int)(x % b)));
    x /= b;
    p -= 18;
  }
  // 最高段连同负号写在 s 的开头，再把填好的部分搬来接在后面。
  char* end = to_chars(s, s + 20, (int)x).ptr;
  return string(s, copy(s + p, s + 60, end));
}

// 主程序
signed main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int n, q;
  cin >> n >> q;
  vector<int> a(n + 1);
  for (int i = 1; i <= n; ++i) cin >> a[i];
  SequenceTreap<10, i128> tree(a);
  while (q--)
  {
    char op;
    int p, v, k;
    cin >> op >> p;
    if (op == 'D') tree.erase(p);
    else
    {
      cin >> v;
      if (op == 'I') tree.insert(p, v);
      else if (op == 'R') tree.set(p, v);
      else
      {
        cin >> k;
        cout << to_decimal(tree.weighted_sum(p, v, k)) << '\n';
      }
    }
  }
}
