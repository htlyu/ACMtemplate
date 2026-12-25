#ifndef ACM_MATH_DIVISORS
#define ACM_MATH_DIVISORS
// 由质因子列表生成全部约数，相同的质因子要挨在一起。
inline vector<int> divisors_from_factors(const vector<int>& factors)
{
  // p 是当前质数，e 是它已出现的次数。
  // 约数个数 cnt 是每个质数的（次数 + 1）相乘，先算好，一次开够。
  // 同一个质数的次数从 e - 1 变成 e，它贡献的那一项就从 e 变成 e + 1。
  int cnt = 1, p = 0, e = 0;
  for (int x : factors)
  {
    if (x != p) p = x, e = 0;
    ++e;
    cnt = cnt / e * (e + 1);
  }
  vector<int> d{1};
  d.reserve(cnt);
  // b 是第一次遇到当前质数时已有的约数个数。
  int b = 0;
  p = 0;
  for (int x : factors)
  {
    int n = d.size();
    if (x != p) p = x, b = n;
    // 最近 b 个约数各乘一次 x，得到 b 个新约数。
    for (int j = n; j < n + b; ++j) d.push_back(d[j - b] * x);
  }
  return d;
}
#endif
