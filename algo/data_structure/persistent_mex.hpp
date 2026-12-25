#ifndef ACM_DATA_STRUCTURE_PERSISTENT_MEX
#define ACM_DATA_STRUCTURE_PERSISTENT_MEX
// 数组不变，求区间 mex（没出现过的最小非负整数）。
struct PersistentMex
{
  // last 是左孩子里各值最后出现位置的最小值。
  // id 是两个孩子中较早写入的那个的编号，另一个就是自己的前一格。
  // id 取反成负数，表示较早写入的是左孩子。0 号是空子树。
  // 节点很多，用 int32_t 省内存。
  struct Node
  {
    int32_t id, last;
  };
  // 前 i 个数对应 ver[i]：root 是那棵树的根，mex 是它们的 mex。
  struct Version
  {
    int32_t root, mex;
  };
  vector<Node> tr{{}};
  vector<Version> ver;

  PersistentMex(const vector<int>& a) : ver(a.size())
  {
    int n = ssize(a) - 1;
    // 先求每个前缀的 mex。seen[x] 是 x 出现过没有，存成 char 会慢。
    // cnt 累计每次更新从叶子走到根要写几个节点。
    vector<int32_t> seen(n + 1);
    int mex = 0, cnt = 0;
    for (int i = 1; i <= n; ++i)
    {
      int x = a[i];
      if (0 <= x && x < n)
      {
        seen[x] = 1;
        if (x <= mex)
        {
          while (seen[mex]) ++mex;
          cnt += bit_width((u64)mex);
        }
      }
      ver[i].mex = mex;
    }
    // 一次补多个值时，除最小的值外，多写的节点总共少于 mex 个。
    tr.reserve(cnt + mex + 1);
    // 不小于整个数组的 mex 的值，不会让答案变，树里不用管。
    int base = 1LL << bit_width((u64)mex);
    // now 是普通线段树，值 x 在 base+x 号叶子。这里 last 是整段的
    // 最小位置，id 是这个点最新一次写入的编号。
    vector<Node> now(2 * base);
    for (int i = 1; i <= n; ++i)
    {
      ver[i].root = ver[i - 1].root;
      int x = a[i], z = ver[i].mex;
      if (x < 0 || x >= mex) continue;
      now[base + x].last = i;
      // 比这时的 mex 还大的值暂时影响不到答案，只记位置，以后再补。
      if (x >= z) continue;
      // mex 变大时，把 x 到 z-1 一起补进树，否则只更新 x。
      int y = x == ver[i - 1].mex ? z - 1 : x;
      // top 是值域从 0 开始、刚好包含 z 的那棵子树的根。
      int top = base >> bit_width((u64)z);
      // 从大到小补。右孩子先停下，等左孩子写完再写父亲，
      // 最后由最小的值 x 一路写到 top。
      for (int j = y; j >= x; --j)
        for (int u = base + j; u > top && (j == x || u % 2 == 0); u /= 2)
        {
          // u 刚写完，在前一格，所以父亲只存兄弟 u^1 的编号。
          auto [id, last] = now[u ^ 1];
          // u & ~1 是两兄弟里的左孩子。写成三目会多跳转，慢一倍。
          tr.push_back({u & 1 ? ~id : id, now[u & ~1LL].last});
          now[u / 2].id = tr.size() - 1;
          now[u / 2].last = min(now[u].last, last);
        }
      ver[i].root = now[top].id;
    }
  }
  // 第 l 到 r 项的 mex。l 是 1 时，建立时已经算好。
  int query(int l, int r) const
  {
    if (l == 1) return ver[r].mex;
    int p = ver[r].root, x = 0;
    // 还剩 d 层。每层往左记 0、往右记 1，拼成的二进制数就是 x。
    for (int d = bit_width((u64)ver[r].mex); d > 0; --d)
    {
      // 走到空子树，说明其中最小的值还没出现过，它就是答案。
      if (!p) return x << d;
      auto [id, last] = tr[p];
      // 左半各值最后的位置都不小于 l，说明它们都在区间里，去右半。
      bool right = last >= l;
      x = 2 * x + right;
      // 去左半先取反。之后 id 非负就是要去的孩子，否则在前一格。
      if (!right) id = ~id;
      p = id >= 0 ? id : p - 1;
    }
    return x;
  }
};
#endif
