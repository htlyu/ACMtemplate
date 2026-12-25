#ifndef ACM_MISC_DANCING_LINKS
#define ACM_MISC_DANCING_LINKS
// 舞蹈链：一张 01 表，每行写着它能盖住哪些列。挑一些行，把列盖住。
// 1 到 m 列必须盖住，后面 k 列是可选列，盖不盖都行。
struct DancingLinks
{
  // 每个 1 是一个结点，同一列的结点上下连成一圈，0 到 m+k 是列头。
  struct Node
  {
    int up, down, col, row;
  };
  int m, rows = 0;
  vector<Node> t;
  // L 和 R 把还没盖住的必盖列串成一圈，0 是起点。cnt 是每列还剩几行。
  // 第 w 行的结点编号是 first[w] 到 first[w+1]-1。ans 是选中的行号。
  vector<int> L, R, cnt, first, ans;
  explicit DancingLinks(int m, int k = 0)
      : m(m), L(m + k + 1), R(m + k + 1), cnt(m + k + 1), first{0, m + k + 1}
  {
    for (int c = 0; c <= m + k; ++c)
    {
      t.push_back({c, c, c, 0});
      L[c] = c ? c - 1 : m;
      R[c] = c < m ? c + 1 : 0;
      // 可选列不进圈，左右都指向自己。
      if (c > m) L[c] = R[c] = c;
    }
  }
  // 加一行，cols 是它盖住的列。返回行号，从 1 开始。
  int add_row(const vector<int>& cols)
  {
    ++rows;
    for (int c : cols)
    {
      int i = t.size(), u = t[c].up;
      t.push_back({u, c, c, rows});
      t[u].down = t[c].up = i;
      ++cnt[c];
    }
    first.push_back(t.size());
    return rows;
  }

  // 盖住 c 列：把它从圈里拿掉，再把所有含 c 的行从别的列里拿掉。
  void cover(int c)
  {
    L[R[c]] = L[c], R[L[c]] = R[c];
    for (int i = t[c].down; i != c; i = t[i].down)
      for (int j = first[t[i].row]; j < first[t[i].row + 1]; ++j)
      {
        if (j == i) continue;
        t[t[j].up].down = t[j].down;
        t[t[j].down].up = t[j].up;
        --cnt[t[j].col];
      }
  }
  // 撤销 cover。被拿掉的结点还记得原来的邻居，倒着接回去就行。
  void uncover(int c)
  {
    for (int i = t[c].up; i != c; i = t[i].up)
      for (int j = first[t[i].row]; j < first[t[i].row + 1]; ++j)
      {
        if (j == i) continue;
        t[t[j].up].down = t[t[j].down].up = j;
        ++cnt[t[j].col];
      }
    L[R[c]] = R[L[c]] = c;
  }
  // 精确覆盖：必盖列恰好盖一次，可选列最多一次。
  // 每找到一组解就调用 found，它返回 true 就停下，返回 false 就接着找。
  bool exact(const function<bool()>& found = [] { return true; })
  {
    ans.clear();
    auto dfs = [&](auto&& self) -> bool
    {
      // 必盖列都盖住了，找到一组解。
      if (!R[0]) return found();
      // 挑剩下行数最少的列，分叉最少。只剩 0 或 1 行就不用再比了。
      int c = R[0];
      for (int i = c; i && cnt[c] > 1; i = R[i])
        if (cnt[i] < cnt[c]) c = i;
      bool ok = false;
      cover(c);
      // 枚举用哪一行盖住 c，这一行的其他列也一起盖住。
      for (int i = t[c].down; i != c && !ok; i = t[i].down)
      {
        int w = t[i].row;
        ans.push_back(w);
        for (int j = first[w]; j < first[w + 1]; ++j)
          if (j != i) cover(t[j].col);
        ok = self(self);
        // 撤销的顺序和盖住时相反，链表才能接对。
        for (int j = first[w + 1] - 1; j >= first[w]; --j)
          if (j != i) uncover(t[j].col);
        if (!ok) ans.pop_back();
      }
      uncover(c);
      return ok;
    };
    return dfs(dfs);
  }

  // 重复覆盖：每个必盖列至少盖一次，返回最少选几行，盖不全返回 inf。
  int min_cover()
  {
    ans.clear();
    // z 是第一个结点的编号，它前面都是列头。len 是一个集合占几个 u64。
    int k = 0, z = cnt.size(), len = m / 64 + 1;
    // 给必盖列重新编号，和它同行的列越少越靠前。id 是新编号，old 是原编号。
    // 可选列的新编号都是 0，不影响搜索。ban[w] 为 1 表示暂时不许选第 w 行。
    vector<int> sum(z), id(z), old(m + 1), ban(rows + 1);
    for (int i = z; i < ssize(t); ++i)
      sum[t[i].col] += first[t[i].row + 1] - first[t[i].row];
    iota(old.begin(), old.end(), 0LL);
    ranges::stable_sort(old, {}, [&](int c) { return sum[c]; });
    // 列的集合用二进制位存。a[w] 是第 w 行的列，near[c] 是和 c 同行过的列。
    using Bits = vector<u64>;
    vector a(rows + 1, Bits(len)), near(m + 1, Bits(len));
    Bits all(len);
    for (int i = 1; i <= m; ++i)
    {
      if (!cnt[i]) return inf;
      id[old[i]] = i;
      all[i / 64] |= 1ULL << (i % 64);
    }
    for (int i = z; i < ssize(t); ++i)
      a[t[i].row][id[t[i].col] / 64] |= 1ULL << (id[t[i].col] % 64);
    for (int i = z; i < ssize(t); ++i)
      for (int j = 0; j < len; ++j) near[id[t[i].col]][j] |= a[t[i].row][j];

    // p 是还没盖住的列，再选不超过 left 行能不能盖完。
    auto dfs = [&](auto&& self, const Bits& p, int left) -> bool
    {
      // 估下界：取一列，删掉和它同行过的列，再取下一列。
      // 取出的列两两不同行，每一列都要单独花一行。b 是第一个取出的列。
      Bits q = p;
      int b = 0, need = 0;
      for (int j = 0; j < len; ++j)
        while (q[j])
        {
          int c = 64 * j + countr_zero(q[j]);
          if (!b) b = c;
          if (++need > left) return false;
          for (int x = j; x < len; ++x) q[x] &= ~near[c][x];
        }
      if (!b) return true;
      // 列出能盖住 b 的行，新盖住的列多的先试。
      vector<array<int, 2>> cand;
      for (int i = t[old[b]].down; i != old[b]; i = t[i].down)
      {
        int w = t[i].row, s = 0;
        if (ban[w]) continue;
        for (int j = 0; j < len; ++j) s += popcount(p[j] & a[w][j]);
        cand.push_back({-s, w});
      }
      ranges::sort(cand);
      vector<int> tried;
      for (auto [s, w] : cand)
      {
        // 若试过的某行 u 能盖住 w 新盖的所有列，w 也不会成功，跳过。
        auto worse = [&](int u)
        {
          for (int j = 0; j < len; ++j)
            if (p[j] & a[w][j] & ~a[u][j]) return false;
          return true;
        };
        if (ranges::none_of(tried, worse))
        {
          for (int j = 0; j < len; ++j) q[j] = p[j] & ~a[w][j];
          ans.push_back(w);
          if (self(self, q, left - 1)) return true;
          ans.pop_back();
          tried.push_back(w);
        }
        // 用 w 的情况已经试完，后面的分支都不再选它。
        ban[w] = 1;
      }
      for (auto [s, w] : cand) ban[w] = 0;
      return false;
    };
    // 从 0 行开始试，第一个够用的 k 就是最少行数。
    while (!dfs(dfs, all, k)) ++k;
    return k;
  }
};
#endif
