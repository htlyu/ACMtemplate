#ifndef ACM_DATA_STRUCTURE_FENWICK_SEGMENT_TREE
#define ACM_DATA_STRUCTURE_FENWICK_SEGMENT_TREE
// 树状数组套权值线段树：改单个位置，在线问区间第 k 小和排名。
struct FenwickSegmentTree
{
  // son 是左孩子编号，右孩子是 son+1，没有孩子时 son 为 0。
  // 没有孩子：这里只有一种值 key，共 cnt 个。
  // 有孩子：cnt 是左半边值域里的个数，往下走只用得到它，key 不用。
  // 用 32 位存，省内存。
  struct Node
  {
    int32_t son, cnt, key;
  };
  // 所有值都在 lo 到 hi 之间，a 是当前数组。
  int n, lo, hi;
  vector<int> a;
  // 树状数组第 i 格是一棵线段树，根就是 t[i]。
  vector<Node> t;
  FenwickSegmentTree(const vector<int>& a, int lo, int hi)
      : n(ssize(a) - 1), lo(lo), hi(hi), a(a), t(n + 1)
  {
    // 第 i 格管 i-lowbit(i)+1 到 i，一格一格建，内存更连续。
    for (int i = 1; i <= n; ++i)
      for (int j = i; j > (i & (i - 1)); --j) put(i, a[j], 1);
  }

  // 在根为 p 的线段树里，把值 x 的个数加上 c。
  void put(int p, int x, int c)
  {
    // 当前节点管 L 到 R 的值。值可能是负数，所以用 >> 1 求中点，
    // 它总是往小取整，除以 2 则会往 0 取整。
    for (int L = lo, R = hi;;)
    {
      auto [son, cnt, key] = t[p];
      // 空位置，或者正好只存着 x，记在这里就行，不用往下走。
      if (!son && (!cnt || key == x))
      {
        t[p].cnt += c;
        t[p].key = x;
        return;
      }
      int m = (L + R) >> 1;
      // 只存着别的值 key：开两个孩子，把它挪到该去的那边。
      if (!son)
      {
        son = t.size();
        t[p].son = son;
        t.resize(son + 2);
        t[son + (key > m)] = {0, cnt, key};
        if (key > m) t[p].cnt = 0;
      }
      if (x <= m) t[p].cnt += c, p = son, R = m;
      else p = son + 1, L = m + 1;
    }
  }
  // 把第 i 项改成 x：每个管着 i 的格子里，删旧值、加新值。
  void set(int i, int x)
  {
    for (int j = i; j <= n; j += j & -j)
    {
      put(j, a[i], -1);
      put(j, x, 1);
    }
    a[i] = x;
  }

  // [l, r] 等于前 r 项减前 l-1 项。对每个要用的根调用 f(根, 正负号)。
  // 两边共同的格子会抵消，走到 l = r 就停。
  void roots(int l, int r, auto f) const
  {
    for (--l; l != r;)
      if (l > r) f(l, -1), l &= l - 1;
      else f(r, 1), r &= r - 1;
  }
  // 第 l 到 r 项里第 k 小的值。
  int kth(int l, int r, int k) const
  {
    // at 里是 num 棵树当前走到的节点和正负号，所有树一起往下走。
    array<pair<int, int>, 64> at;
    int num = 0;
    roots(l, r, [&](int p, int sign) { at[num++] = {p, sign}; });
    int L = lo, R = hi;
    while (L < R)
    {
      int m = (L + R) >> 1, small = 0;
      // small 是区间里不超过 m 的数的个数，够 k 个就去左半边。
      for (int i = 0; i < num; ++i)
      {
        auto [son, cnt, key] = t[at[i].first];
        if (son || key <= m) small += cnt * at[i].second;
      }
      bool right = k > small;
      if (right) k -= small, L = m + 1;
      else R = m;
      // 有孩子就走下去。只存一种值的，这个值在那半边才留下。
      int keep = 0;
      for (int i = 0; i < num; ++i)
      {
        auto [p, sign] = at[i];
        auto [son, cnt, key] = t[p];
        if (son || (key > m) == right) at[keep++] = {son ? son + right : p, sign};
      }
      num = keep;
    }
    return L;
  }
  // 第 l 到 r 项里小于 x 的个数。
  int count_less(int l, int r, int x) const
  {
    int ans = 0;
    // 每棵树里从根走向 x，往右走时左半边都小于 x，整批算上。
    roots(l, r,
          [&](int p, int sign)
          {
            int L = lo, R = hi;
            while (t[p].son)
            {
              int m = (L + R) >> 1;
              if (x <= m) p = t[p].son, R = m;
              else ans += sign * t[p].cnt, p = t[p].son + 1, L = m + 1;
            }
            if (t[p].key < x) ans += sign * t[p].cnt;
          });
    return ans;
  }
};
#endif
