#ifndef ACM_STRING_BORDER_SERIES
#define ACM_STRING_BORDER_SERIES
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
#endif
