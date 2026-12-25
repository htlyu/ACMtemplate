// CF914F。读小写串和 q 个操作。1 i c 修改字符，2 l r t 查询 t 在闭区间 [l,r]
// 中的出现次数。输入下标从 1 开始，模板中统一换成从 0 开始的半开区间。
#include <bits/stdc++.h>
using namespace std;

#define int long long
using u64 = unsigned long long;
using u128 = __uint128_t;
const int inf = 4e18;

// 可单点改字符的文本，查询模式串出现的位置。下标从 0 开始。
struct BitsetMatcher
{
  string text;
  // pos[x] 按位记录字母 x 的位置，每 64 个位置存一个 u64。
  array<vector<u64>, 26> pos;
  explicit BitsetMatcher(string_view s) : text(s)
  {
    for (auto& a : pos) a.resize(s.size() / 64 + 2);
    for (int i = 0; i < ssize(s); ++i) pos[s[i] - 'a'][i / 64] |= 1ULL << (i % 64);
  }
  void set(int i, char c)
  {
    // 异或翻转一位：旧字母的 1 变 0，新字母的 0 变 1。
    // 新旧字母相同时翻两次，等于没改。
    u64 b = 1ULL << (i % 64);
    pos[text[i] - 'a'][i / 64] ^= b;
    pos[c - 'a'][i / 64] ^= b;
    text[i] = c;
  }
  // 在 [l,r) 中找 p，每次交给 visit(i,b)。b 的第 j 位为 1 表示
  // i+j 是匹配起点。visit 返回 true 就停止。
  void blocks(int l, int r, string_view p, auto visit) const
  {
    // last 是最后一个可能的起点，pivot 是头两个字母后先查模式的第几位，
    // budget 是还能做多少次按字母检查。
    int last = r - ssize(p), pivot = ssize(p) - 1, budget = (r - l) / 2;
    for (int i = l / 64 * 64; i <= last; i += 64)
    {
      // 检查次数用完，从本块开头改用 KMP。之前的起点都已查完。
      if (budget < 0)
      {
        vector<int> f(p.size() + 1);
        auto advance = [&](int j, char c)
        {
          while (j && p[j] != c) j = f[j];
          return j + (p[j] == c);
        };
        for (int j = 1; j < ssize(p); ++j) f[j + 1] = advance(f[j], p[j]);
        for (int j = 0; i < r; ++i)
        {
          j = advance(j, text[i]);
          if (j == ssize(p))
          {
            if (visit(i + 1 - j, 1)) break;
            j = f[j];
          }
        }
        return;
      }
      // b 的每一位代表一个候选起点。先用模式的头两个字母筛。
      int k = i / 64;
      u64 b = p.empty() ? ~0ULL : pos[p[0] - 'a'][k];
      if (p.size() > 1)
      {
        auto& a = pos[p[1] - 'a'];
        b &= a[k] >> 1 | a[k + 1] << 63;
      }
      // 去掉区间外的起点。
      if (i < l) b &= ~0ULL << (l - i);
      if (i + 63 > last) b &= ~0ULL >> (i + 63 - last);
      // 轮流检查其余字母，j 是已检查的个数。
      // 候选全被排除时 pivot 不动，下一块先查它。
      int j = min<int>(2, ssize(p));
      for (; b && j < ssize(p); ++j)
      {
        auto& a = pos[p[pivot] - 'a'];
        int q = k + pivot / 64;
        // 拼接相邻两个 u64 再右移，取出各起点后第 pivot 位的情况。
        // 拼起来有 128 位，所以这里要用 u128。
        b &= ((u128)a[q + 1] << 64 | a[q]) >> (pivot % 64);
        if (b)
        {
          ++pivot;
          if (pivot == ssize(p)) pivot = 2;
        }
      }
      budget -= j;
      if (b && visit(i, b)) break;
    }
  }
  int count(int l, int r, string_view p) const
  {
    int ans = 0;
    blocks(l, r, p,
           [&](int, u64 b)
           {
             ans += popcount(b);
             return false;
           });
    return ans;
  }
  // 包含至少 k 次匹配的最短子串长度，无解返回 -1。
  int shortest(int k, string_view p) const
  {
    if (k <= 0) return 0;
    if (k > ssize(text) - ssize(p) + 1) return -1;
    // a 循环存最近 k 个起点，h 是下次写入处，存满后也是最早的一个。
    // found 是已找到的起点数，best 是首尾两个起点的最小距离。
    vector<int> a(k);
    int h = 0, found = 0, best = inf;
    blocks(0, text.size(), p,
           [&](int i, u64 b)
           {
             for (; b; b &= b - 1)
             {
               int x = i + countr_zero(b);
               a[h++] = x;
               if (h == k) h = 0;
               ++found;
               if (found >= k) best = min(best, x - a[h]);
               // k 个不同起点至少相差 k-1，已经最短，提前结束。
               if (best == k - 1) return true;
             }
             return false;
           });
    return best == inf ? -1 : best + ssize(p);
  }
};

// 主程序
signed main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  string s;
  int q;
  cin >> s >> q;
  BitsetMatcher matcher(s);
  while (q--)
  {
    int op, l;
    cin >> op >> l;
    if (op == 1)
    {
      char c;
      cin >> c;
      matcher.set(l - 1, c);
    }
    else
    {
      int r;
      string t;
      cin >> r >> t;
      cout << matcher.count(l - 1, r, t) << '\n';
    }
  }
}
