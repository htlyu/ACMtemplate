#ifndef ACM_STRING_WILDCARD_MATCH
#define ACM_STRING_WILDCARD_MATCH
// 带通配符的匹配：返回 p 在 s 中能对上的所有起点，可以重叠。
// s 和 p 里都可以有通配符 w，它能对上任意一个字符。
vector<int> wildcard_match(string_view s, string_view p, char w = '?')
{
  int n = s.size(), k = p.size();
  if (k > n) return {};
  // 可能的起点是 0 到 n-k，要用 m 个 u64 才存得下。
  int m = (n - k) / 64 + 1;
  // ok[c] 按位记录 s 的哪些位置能对上字符 c。
  // 只开模式用到的行，按 unsigned char 索引。
  array<vector<u64>, 256> ok;
  auto& wild = ok[(unsigned char)w];
  wild.resize(n / 64 + 8);
  for (unsigned char c : p)
    if (ok[c].empty()) ok[c].resize(wild.size());
  for (int i = 0; i < n; ++i)
  {
    auto& a = ok[(unsigned char)s[i]];
    if (!a.empty()) a[i / 64] |= 1ULL << (i % 64);
  }
  for (auto& a : ok)
    if (!a.empty())
      for (int i = 0; i <= n / 64; ++i) a[i] |= wild[i];
  ranges::fill(wild, ~0ULL);
  // 末尾补通配符，下面每次取四个字符就不会越界。ok 也因此多开 8 个。
  string t(p);
  t.resize(k + 256, w);
  // 模式第 j 个字符对应的那一排，已经跳过前面的整块。
  auto row = [&](int j) { return &ok[(unsigned char)t[j]][j / 64]; };
  // 处理余数 r 时，v 的第 i+r 位为 1 表示起点 i 还没被排除。
  vector<u64> v(m + 2, ~0ULL);
  // 只处理仍有候选的连续块范围。右移时左端可能多出一块。
  int l = 0, h = m;
  v[m + 1] = 0;
  for (int r = 63; r >= 0; --r)
  {
    // r 减少 1，所有起点跟着右移一位。
    if (l) --l;
    for (int x = l; x <= h; ++x) v[x] = v[x] >> 1 | v[x + 1] << 63;
    // 第 j=r,r+64,… 个字符只差整块，不用再移位。四个一起查更快。
    for (int j = r; j < k; j += 256)
    {
      if (t[j] == w && t[j + 64] == w && t[j + 128] == w && t[j + 192] == w) continue;
      auto *a = row(j), *b = row(j + 64), *c = row(j + 128), *d = row(j + 192);
      for (int x = l; x <= h; ++x) v[x] &= a[x] & b[x] & c[x] & d[x];
      while (l <= h && !v[l]) ++l;
      if (l > h) return {};
      while (!v[h]) --h;
    }
  }
  vector<int> ans;
  for (int i = 0; i <= n - k; ++i)
    if (v[i / 64] >> (i % 64) & 1) ans.push_back(i);
  return ans;
}
#endif
