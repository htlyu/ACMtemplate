#ifndef ACM_STRING_WIDE_HASH
#define ACM_STRING_WIDE_HASH
// 单模哈希：模数约 9×10^18，一个 64 位整数就是哈希值。
struct WideHash
{
  static constexpr int mod = 9000000000032007943, base = 1709;
  // h[i] 是前 i 个字符的哈希，power[i] 是 base 的 i 次方，都已取模。
  vector<int> h, power;
  explicit WideHash(string_view s) : h(s.size() + 1), power(h.size())
  {
    power[0] = 1;
    for (int i = 0; i < ssize(s); ++i)
    {
      // 余数约 9×10^18，乘 base 会超 long long。加 1 防止字符值为 0。
      h[i + 1] = ((u128)h[i] * base + (unsigned char)s[i] + 1) % mod;
      power[i + 1] = (u128)power[i] * base % mod;
    }
  }
  // 把长 len 的 b 接到 a 后面。余数相乘约 8×10^37，所以用 u128。
  int combine(int a, int b, int len) const { return ((u128)a * power[len] + b) % mod; }
  // 子串 [l,r)：h[l] 左移 r-l 位，再从 h[r] 中减掉。用 mod 减免得为负。
  int get(int l, int r) const { return ((u128)(mod - h[l]) * power[r - l] + h[r]) % mod; }
};
#endif
