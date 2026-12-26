#ifndef ACM_MISC_FRACTIONAL
#define ACM_MISC_FRACTIONAL
// 每项前两个数为分子和正分母，后面可带编号。
// 把一组最优的 k 项换到数组开头，返回对应的分子和与分母和。
template <class T> pair<int, int> select_ratio(vector<T>& a, int k)
{
  auto sum = [&]()
  {
    int p = 0, q = 0;
    for (int i = 0; i < k; ++i) p += get<0>(a[i]), q += get<1>(a[i]);
    return pair{p, q};
  };
  auto [p, q] = sum();
  while (true)
  {
    // 换题改这里。分数大于 p/q 的项得正分，比较全程用整数。
    auto score = [&](const T& t) { return (i128)q * get<0>(t) - (i128)p * get<1>(t); };
    nth_element(a.begin(), a.begin() + k, a.end(),
                [&](const T& s, const T& t) { return score(s) > score(t); });
    auto [u, v] = sum();
    // 停止时两组比值相同。返回重排后这组的实际和，便于还原。
    if ((i128)u * q <= (i128)p * v) return {u, v};
    p = u, q = v;
  }
}
// 只问最大值时，保持原调用和数组顺序。
inline long double max_ratio(vector<pair<int, int>> a, int k)
{
  auto [p, q] = select_ratio(a, k);
  return (long double)p / q;
}
#endif
