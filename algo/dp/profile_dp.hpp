#ifndef ACM_DATA_STRUCTURE_HASH_TABLE
#define ACM_DATA_STRUCTURE_HASH_TABLE
// 哈希表：整数键对应整数值，用来代替 map 做计数。
struct HashTable
{
  // next 是同一个桶里的下一项，0 表示没有。
  struct Node
  {
    u64 key;
    int value, next;
  };
  // head[b] 是第 b 个桶的第一项在 nodes 里的下标。
  // nodes[0] 占位且值为 0，查不到的键都对应它。
  vector<int> head;
  vector<Node> nodes;

  // 用时间做随机种子，让别人没法提前造出冲突数据。
  inline static mt19937_64 gen{
      u64(chrono::steady_clock::now().time_since_epoch().count())};
  u64 mul;
  // 把最低位设为 1，保证乘数是奇数。
  HashTable(int n, u64 seed = gen()) : head(n), mul(seed | 1)
  {
    nodes.reserve(n + 1);
    nodes.emplace_back();
  }
  // 取乘积的高 32 位，再按比例缩放到 0 到桶数减一。
  int bucket(u64 x) const { return (x * mul >> 32) * head.size() >> 32; }
  int find(u64 x) const
  {
    for (int i = head[bucket(x)]; i; i = nodes[i].next)
      if (nodes[i].key == x) return i;
    return 0;
  }
  bool contains(u64 x) const { return find(x); }
  int get(u64 x) const { return nodes[find(x)].value; }
  int& operator[](u64 x)
  {
    if (int i = find(x)) return nodes[i].value;
    // 键不存在：新建一项，插到所在桶的最前面。
    int id = ssize(nodes), b = bucket(x);
    nodes.emplace_back(x, 0, head[b]);
    head[b] = id;
    // 项数超过桶数时，桶数翻倍，所有项重新分桶。
    if (id > ssize(head))
    {
      head.assign(head.size() * 2, 0);
      for (int i = 1; i < ssize(nodes); ++i)
      {
        b = bucket(nodes[i].key);
        nodes[i].next = head[b];
        head[b] = i;
      }
    }
    return nodes.back().value;
  }
  void clear()
  {
    // 项多就清空全部桶，项少就只清用过的桶。
    if (nodes.size() * 4 >= head.size()) ranges::fill(head, 0);
    else
      for (auto& a : nodes) head[bucket(a.key)] = 0;
    nodes.resize(1);
  }
};
#endif

#ifndef ACM_DP_PROFILE_DP
#define ACM_DP_PROFILE_DP
// 骨牌覆盖：用 1×2 的骨牌铺满所有空格，求方案数。
int domino_tilings(const vector<string>& a, int mod = inf)
{
  int m = a[0].size();
  // f[s]：从上到下、从左到右处理到当前格时，状态为 s 的方案数。
  // s 的第 j 位为 1：第 j 列下一个要处理的格子已被骨牌占住。
  vector<int> f(1 << m);
  f[0] = 1;
  for (auto& row : a)
    for (int j = 0; j < m; ++j)
    {
      int b = 1 << j;
      // 只差第 j 位的 s 和 s + b 一起更新。h 是比第 j 位高的部分。
      for (int h = 0; h < 1 << m; h += 2 * b)
        for (int s = h; s < h + b; ++s)
        {
          // 改题主要改这里。x、y 是当前格空着、被占住的旧方案数。
          int x = f[s], y = f[s + b];
          // 空着时竖放会占住下一行同列，方案数 x 存到 s + b。
          // 横放占住右边一格。先算的 f[s - b] 已存好横放前的方案数。
          if (h & 2 * b) y += f[s - b];
          if (y >= mod) y -= mod;
          // 障碍上不能有骨牌，只留空着的方案。
          if (row[j] == '#') y = x, x = 0;
          f[s] = y;
          f[s + b] = x;
        }
    }
  return f[0];
}

// 单条回路：沿四个方向走，不重复经过格子，求圈的条数。
// # 不能走，. 必须走，* 可走可不走。
int single_loops(vector<string> a, int mod = inf)
{
  int n = a.size(), m = a[0].size(), last = -1, ans = 0;
  // last 是最后一个必走格的编号，圈不能在它之前封口。
  for (int i = 0; i < n * m; ++i)
    if (a[i / m][i % m] == '.') last = i;
  // 右边和下边补上障碍，后面不用判断越界。
  for (auto& row : a) row += '#';
  a.emplace_back(m + 1, '#');
  // 改题主要改这里：两批方案到了同一个状态，怎么合并。
  auto merge = [&](int& x, int v)
  {
    x += v;
    if (x >= mod) x -= mod;
  };
  // 状态是 m + 1 个插头，每个占两位，从低位往高位对应从左往右。
  // 0 没有线，1 是一段线的左端，2 是右端，像配对的左右括号。
  HashTable f(1 << (m + 4)), g(1 << (m + 4));
  f[0] = 1;
  for (int i = 0; i < n; ++i)
    for (int j = 0; j < m; ++j)
    {
      g.clear();
      int p = 2 * j;
      bool down = a[i + 1][j] != '#', right = a[i][j + 1] != '#';
      for (int k = 1; k < ssize(f.nodes); ++k)
      {
        int s = f.nodes[k].key, v = f.nodes[k].value;
        // 换行时整体右移一列，空出最左边的插头。
        if (!j) s <<= 2;
        // L、U 是从左边、上边进来的插头，t 是去掉它们的状态。
        int L = s >> p & 3, U = s >> (p + 2) & 3;
        int t = s ^ L << p ^ U << (p + 2);
        if (!L && !U && a[i][j] != '.') merge(g[t], v);
        if (a[i][j] == '#') continue;
        // 从这里往下都会走这一格。求最大权时在此处加上权值。
        // 两头都有线时看最后三个分支。相同：相连后要改一端的记号。
        // L 是 2、U 是 1：直接连成一段，记号不变。
        // L 是 1、U 是 2：同一段首尾相接，圈封口，不能剩别的线。
        if (!L && !U)
        {
          // 新开一段线，向下是左端 1，向右是右端 2。
          if (down && right) merge(g[t | 9LL << p], v);
        }
        else if (!L || !U)
        {
          if (down) merge(g[t | (L | U) << p], v);
          if (right) merge(g[t | (L | U) << (p + 2)], v);
        }
        else if (L == U)
        {
          // 都是左端时，U 那段的右端变成左端。都是右端则反过来。
          // 遇左端加一、右端减一，数到 0 就是它。异或 3 让 1、2 互换。
          int d = L == 1 ? 2 : -2, q = L == 1 ? p + 2 : p, c = 0;
          for (;; q += d)
          {
            int x = s >> q & 3;
            c += (x & 1) - (x >> 1);
            if (!c) break;
          }
          merge(g[t ^ 3LL << q], v);
        }
        else if (L == 2) merge(g[t], v);
        else if (!t && i * m + j >= last) merge(ans, v);
      }
      swap(f, g);
    }
  return ans;
}
#endif
