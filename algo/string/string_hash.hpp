#ifndef ACM_STRING_STRING_HASH
#define ACM_STRING_STRING_HASH
// 双模哈希：O(1) 取子串的哈希值，两个模数下都相同才认为子串相等。
struct StringHash
{
  using Hash = array<int, 2>;
  // 换题改这里：怕被人造数据卡，就把 base 换成别的四位数。
  static constexpr Hash mod{1000000007, 1000000009}, base{1109, 3307};
  // h[i] 是前 i 个字符的哈希，power[i] 是 base 的 i 次方，都已取模。
  // 用 32 位存，省内存也更快。
  vector<array<uint32_t, 2>> h, power;
  explicit StringHash(string_view s) : h(s.size() + 1), power(h.size())
  {
    power[0] = {1, 1};
    for (int i = 0; i < ssize(s); ++i)
      for (int j : {0, 1})
      {
        // 原值乘 base 相当于左移一位，再加上新字符。
        // 字符值加 1 后不会是 0。否则开头多几个 0，哈希值看不出来。
        h[i + 1][j] = (h[i][j] * base[j] + (unsigned char)s[i] + 1) % mod[j];
        power[i + 1][j] = power[i][j] * base[j] % mod[j];
      }
  }
  // 把长 len 的 b 接到 a 后面：a 左移 len 位，再加 b。
  Hash combine(Hash a, Hash b, int len) const
  {
    for (int j : {0, 1}) a[j] = (a[j] * power[len][j] + b[j]) % mod[j];
    return a;
  }
  // 子串 [l,r)：从 h[r] 中减去前 l 个字符的影响。
  // h[l] 左移 r-l 位后才和 h[r] 对齐。用 mod 减它，免得出现负数。
  Hash get(int l, int r) const
  {
    Hash ans;
    for (int j : {0, 1})
      ans[j] = ((mod[j] - h[l][j]) * power[r - l][j] + h[r][j]) % mod[j];
    return ans;
  }
};
#endif
