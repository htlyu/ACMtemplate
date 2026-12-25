#ifndef ACM_MISC_DYNAMIC_BITSET
#define ACM_MISC_DYNAMIC_BITSET
// 动态 bitset：长度可以运行时才定的 01 串，64 位一组打包存。
struct DynamicBitset
{
  using B = DynamicBitset;
  // n 是总位数。w[j] 存第 64j 到 64j+63 位，低位在前。
  int n;
  vector<u64> w;
  explicit DynamicBitset(int n = 0, bool value = false) : n(n)
  {
    w.assign((n + 63) / 64, value ? ~0ULL : 0);
    trim();
  }
  // 把最后一组里超出 n 的位清零，否则计数和比较会出错。
  B& trim()
  {
    if (n % 64) w.back() &= (1ULL << (n % 64)) - 1;
    return *this;
  }
  int size() const { return n; }
  bool test(int i) const { return w[i / 64] >> (i % 64) & 1; }
  bool operator[](int i) const { return test(i); }
  // 当前值与目标不同才翻转这一位。
  B& set(int i, bool value = true)
  {
    w[i / 64] ^= u64(test(i) != value) << (i % 64);
    return *this;
  }
  B& flip(int i) { return set(i, !test(i)); }
  B& reset(int i) { return set(i, false); }
  B& reset()
  {
    ranges::fill(w, 0);
    return *this;
  }
  B& set()
  {
    ranges::fill(w, ~0ULL);
    return trim();
  }
  B& flip()
  {
    for (auto& x : w) x = ~x;
    return trim();
  }
  // 取第 i 到 i+63 位，第 i 位放在结果最低位，越界的位当 0。
  u64 window(int i) const
  {
    if (i >= n || i <= -64) return 0;
    // 相邻两组拼起来有 128 位，u64 放不下，所以用 u128，拼好再右移。
    // i 为负时 j 是 -1，低的一组当 0。
    int j = i >> 6;
    u128 x = j < 0 ? 0 : w[j];
    if (j + 1 < ssize(w)) x |= u128(w[j + 1]) << 64;
    return x >> (i & 63);
  }
  // 整体移位：第 x 位移到第 x+k 位，k 为负就往低位移。
  B& operator<<=(int k)
  {
    if (k >= n || k <= -n) return reset();
    // 拆成先移 d 整组、再移 r 位，m 是移完还留下的组数。
    int d = abs(k) / 64, r = abs(k) % 64, m = ssize(w) - d;
    // r 为 0 要单独搬整组，因为 u64 右移 64 位是未定义行为。
    if (!r)
    {
      if (k > 0) shift_right(w.begin(), w.end(), d);
      else shift_left(w.begin(), w.end(), d);
    }
    else if (k > 0)
    {
      // 往高位移要从高组写起，免得盖掉还没读的低组。
      for (int i = m; i--;) w[i + d] = w[i] << r | (i ? w[i - 1] >> (64 - r) : 0);
    }
    else
    {
      // 往低位移则相反，从低组写起。
      for (int i = 0; i < m; i++)
        w[i] = w[i + d] >> r | (i + 1 < m ? w[i + d + 1] << (64 - r) : 0);
    }
    // 移空的 d 组填 0。
    fill_n(w.begin() + (k > 0 ? 0 : m), d, 0);
    return trim();
  }
  // 右移 k 就是左移 -k。
  B& operator>>=(int k) { return *this <<= -k; }
  // 两个等长 bitset 逐组做运算 op，与、或、异或共用它。
  B& combine(const B& b, auto op)
  {
    for (int i = 0; i < ssize(w); ++i) w[i] = op(w[i], b.w[i]);
    return *this;
  }
  B& operator&=(const B& b) { return combine(b, bit_and<>()); }
  B& operator|=(const B& b) { return combine(b, bit_or<>()); }
  B& operator^=(const B& b) { return combine(b, bit_xor<>()); }
  // 下面的 a 是复制来的一份，改完直接交出去，原来的 bitset 不变。
  friend auto operator&(B a, const B& b) { return move(a &= b); }
  friend auto operator|(B a, const B& b) { return move(a |= b); }
  friend auto operator^(B a, const B& b) { return move(a ^= b); }
  friend auto operator<<(B a, int k) { return move(a <<= k); }
  friend auto operator>>(B a, int k) { return move(a >>= k); }
  friend auto operator~(B a) { return move(a.flip()); }
  bool operator==(const B&) const = default;
  bool any() const { return ranges::any_of(w, identity{}); }
  bool none() const { return !any(); }
  // 数有多少个 1。
  int count() const
  {
    int cnt = 0;
    // 不用 popcount：默认的编译选项下它要调用函数，这样写约快一倍。
    // 二进制下 z/3 是 0101…，z/5 是 0011…，z/17 是 00001111…。
    // 用它们隔段取位再相加，依次得到每 2、4、8 位里 1 的个数。
    // 乘 z/255 把 8 个字节加到最高字节，再右移 56 位取出。
    constexpr u64 z = ~0ULL;
    for (u64 x : w)
    {
      x -= (x >> 1) & (z / 3);
      x = (x & (z / 5)) + ((x >> 2) & (z / 5));
      cnt += ((x + (x >> 4)) & (z / 17)) * (z / 255) >> 56;
    }
    return cnt;
  }
  // 找严格大于 i 的第一个 1，没有就返回 n。
  int find_next(int i) const
  {
    i = max(i + 1, 0LL);
    // m 只在第一组里挡掉起点之前的位，之后各组全看。
    u64 m = ~0ULL << (i % 64);
    for (int j = i / 64; j < ssize(w); ++j, m = ~0ULL)
      if (u64 x = w[j] & m) return j * 64 + countr_zero(x);
    return n;
  }
  int find_first() const { return find_next(-1); }
};
#endif
