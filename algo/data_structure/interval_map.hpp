#ifndef ACM_DATA_STRUCTURE_INTERVAL_MAP
#define ACM_DATA_STRUCTURE_INTERVAL_MAP
// 珂朵莉树：把数组切成若干段，每段里的值都一样，按段存。
template <class T> struct IntervalMap
{
  // 用左端点代表一段：to[s] 是它的右端点，val[s] 是它的值。
  // 不是左端点的位置，这两个数组里是过期内容，不会去读。
  vector<T> val;
  vector<int> to;
  // mark[0] 用二进制位标出哪些位置是左端点，64 个位置挤一个数。
  // 上一层的一位表示下一层对应的那个数是否非零。
  vector<vector<u64>> mark;
  // 一开始每个位置自成一段。0 号位永远是左端点，往左找必有结果。
  explicit IntervalMap(const vector<T>& a) : val(a), to(a.size())
  {
    iota(to.begin(), to.end(), 0LL);
    // 逐层往上建，每层的长度约是下一层的 64 分之一，直到只剩一个数。
    for (int n = ssize(a) / 64 + 1;; n = n / 64 + 1)
    {
      mark.push_back(vector<u64>(n, ~0ULL));
      if (n == 1) break;
    }
  }

  // 返回 x 所在段的左端点，也就是不超过 x 的最后一个左端点。
  int find(int x) const
  {
    // x >> 6 是除以 64，得到第几个数。x & 63 是余数，得到第几位。
    // 左移后只剩不超过 x 的位。全是 0 就到上一层找更左边的数。
    int h = 0;
    u64 w = mark[0][x >> 6] << (63 - (x & 63));
    while (!w)
    {
      x = (x >> 6) - 1, ++h;
      w = mark[h][x >> 6] << (63 - (x & 63));
    }
    x -= countl_zero(w);
    // 逐层往下，每层都取最靠右的 1。
    while (h--) x = x * 64 + 63 - countl_zero(mark[h][x]);
    return x;
  }
  // 从 x 前面切一刀，让 x 成为左端点。
  void split(int x)
  {
    if (x >= ssize(to)) return;
    int s = find(x);
    if (s == x) return;
    val[x] = val[s];
    to[x] = to[s];
    to[s] = x - 1;
    for (auto& w : mark) w[x >> 6] |= 1ULL << (x & 63), x >>= 6;
  }
  // 从左到右对 [l, r] 里每一段调用 f(段左端, 段右端, 段的值)。
  template <class F> void walk(int l, int r, F f)
  {
    split(l), split(r + 1);
    for (int s = l; s <= r; s = to[s] + 1) f(s, to[s], val[s]);
  }
  // 把 [l, r] 全部改成 v，合成一段。
  void assign(int l, int r, T v)
  {
    split(l), split(r + 1);
    // 擦掉 l 以外的左端点。擦完这个数还有别的 1，上一层就不用改。
    for (int s = to[l] + 1; s <= r; s = to[s] + 1)
    {
      int x = s;
      for (auto& w : mark)
      {
        w[x >> 6] &= ~(1ULL << (x & 63));
        if (w[x >> 6]) break;
        x >>= 6;
      }
    }
    val[l] = v;
    to[l] = r;
  }
};
#endif
