#ifndef ACM_LINEAR_ALGEBRA_WIDE_XOR_BASIS
#define ACM_LINEAR_ALGEBRA_WIDE_XOR_BASIS
// 位数可以超过 64 的异或线性基，求选若干个数的最大异或值。
struct WideXorBasis
{
  // 一个 u64 叫一个字，一个数占 words 个字，低位的字在前。
  // rank 是真正存下的行数。
  int bits, words, rank = 0;
  // 每行去掉了高处全为 0 的字，所以最后一个字一定非零。
  vector<vector<u64>> row;
  explicit WideXorBasis(int bits) : bits(bits), words((bits + 63) / 64) {}
  // 让 x 异或上一些行，变得尽量小。必须按插入顺序处理：
  // 后插的行在旧行的最高位上都是 0，不会改乱前面的结果。
  void reduce(vector<u64>& x) const
  {
    for (auto& y : row)
    {
      int i = ssize(y) - 1;
      // 异或后这个字变小，说明 x 在 y 的最高位上是 1，要消掉。
      if ((x[i] ^ y[i]) < x[i])
        for (int k = 0; k <= i; ++k) x[k] ^= y[k];
    }
  }
  bool insert(vector<u64> x)
  {
    if (rank == bits) return false;
    // 清掉最高一个字里超出 bits 的位。
    if (bits % 64) x.back() &= (1ULL << (bits % 64)) - 1;
    reduce(x);
    // 去掉高处的 0。全为 0 说明 x 能由已有的行异或出来。
    while (!x.empty() && !x.back()) x.pop_back();
    if (x.empty()) return false;
    row.push_back(x);
    ++rank;
    return true;
  }
  vector<u64> max_xor() const
  {
    // 从全 1 出发变到最小，再逐位取反，就得到最大异或值。
    vector<u64> x(words, ~0ULL);
    reduce(x);
    for (auto& w : x) w = ~w;
    return x;
  }
};
#endif
