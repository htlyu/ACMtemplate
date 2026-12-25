// 读 n 行 x,a,b，解码当前符号为 (x+ans) mod n。对每个非空 border（含整串）
// 将 a 乘上该 border 作为后缀的起点权值 b 并累加到 ans，逐行输出，要求中间值可存入 i128。
#include <bits/stdc++.h>
using namespace std;

#define int long long
using i128 = __int128_t;

// 把 128 位整数变成十进制字符串，负数也可以。
inline string to_decimal(i128 x)
{
  const int b = 1e18;
  // 从 s 的末尾往前填，s[p] 是已填部分的第一个字符。
  char s[60];
  int p = 60;
  // long long 还装不下，就切下最低 18 位。余数可能是负数，取绝对值。
  // 加 b 能保住前导零，开头多出来的 1 落在 s[p-1]，不会用到。
  while (x != (int)x)
  {
    to_chars(s + p - 19, s + p, b + abs((int)(x % b)));
    x /= b;
    p -= 18;
  }
  // 最高段连同负号写在 s 的开头，再把填好的部分搬来接在后面。
  char* end = to_chars(s, s + 20, (int)x).ptr;
  return string(s, copy(s + p, s + 60, end));
}

// 逐个追加符号，求所有与前缀相同的后缀的起点权值和。
struct BorderSeries
{
  // fail 是加入本符号前最长相等前后缀（不算整串）的长度，没有为 -1。
  // jump 也是这样的长度，但只在前缀的后一个符号不是 x 的里面取最长。
  struct Item
  {
    int x, w, fail, jump;
  };
  vector<Item> s;
  // longest 是当前最长的相等前后缀的长度，不算整串。sum 是答案。
  int longest = -1, sum = 0;
  int append(int x, int w)
  {
    // p 从旧的最长相等长度开始，它对应的后缀起点是 n-p。
    int n = s.size(), p = longest;
    longest = 0;
    // 长度 p 后面也是 x 时，比它短的答案已经存在 s[p].jump 里。
    int jump = p >= 0 && s[p].x == x ? s[p].jump : p;
    s.push_back({x, w, p, jump});
    // 新起点先算进去，不合格再在下面扣掉。
    sum += w;
    while (p >= 0)
    {
      auto& a = s[p];
      if (a.x == x)
      {
        // 能接上 x。后一个符号同为 x 的更短前缀也能接上，一起跳过。
        longest = max(longest, p + 1);
        p = a.jump;
      }
      else
      {
        // 接不上 x，起点 n-p 以后也不会再合格，永久扣掉。
        sum -= s[n - p].w;
        p = a.fail;
      }
    }
    return sum;
  }
};

// 主程序
signed main()
{
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int n;
  cin >> n;
  BorderSeries series;
  i128 ans = 0;
  for (int i = 0; i < n; ++i)
  {
    int x, a, b;
    cin >> x >> a >> b;
    int symbol = ((ans % n + x) % n + n) % n;
    // 权值和在 long long 内，但再乘 a 会超，所以先把 a 转成 i128。
    ans += (i128)a * series.append(symbol, b);
    cout << to_decimal(ans) << '\n';
  }
}
