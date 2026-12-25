#ifndef ACM_DP_SUM_OVER_SUBSETS
#define ACM_DP_SUM_OVER_SUBSETS
// 高维前缀和的骨架，原地改 f，长度必须是 2 的幂。
// 逐位处理：下标只差这一位的两个数配成一对，调用一次 step(x, y)。
// x 的这位是 0（不含这个元素），y 的这位是 1（含这个元素）。
template <class T> void sos_sweep(vector<T>& f, auto step)
{
  // n 是 2 的 k 次方，k 就是要处理几位。
  int n = f.size(), k = countr_zero(f.size()), h = 1;
  // k 是奇数时先单独做最低位，剩下的位正好两位一组。
  if (k % 2)
  {
    for (int i = 0; i < n; i += 2) step(f[i], f[i + 1]);
    h = 2;
  }
  // 两位一起做，数组少扫一半遍数，更快。h 是较低那一位的值。
  for (; h < n; h *= 4)
    for (int i = 0; i < n; i += 4 * h)
      for (int j = i; j < i + h; ++j)
      {
        // 这两位分别是 00、01、10、11 的四个数。先做低位，再做高位。
        T a = f[j], b = f[j + h], c = f[j + 2 * h], d = f[j + 3 * h];
        step(a, b), step(c, d), step(a, c), step(b, d);
        f[j] = a, f[j + h] = b, f[j + 2 * h] = c, f[j + 3 * h] = d;
      }
}
// 换题改下面几行里的运算，例如改成取最大值、取模加。
// 子集和：f[s] 变成 s 的所有子集原来的 f 之和。diff 是它的还原。
inline void sos_subset_sum(vector<int>& f)
{
  sos_sweep(f, [](int& x, int& y) { y += x; });
}
inline void sos_subset_diff(vector<int>& f)
{
  sos_sweep(f, [](int& x, int& y) { y -= x; });
}
// 超集和：f[s] 变成所有包含 s 的集合原来的 f 之和。diff 是它的还原。
inline void sos_superset_sum(vector<int>& f)
{
  sos_sweep(f, [](int& x, int& y) { x += y; });
}
inline void sos_superset_diff(vector<int>& f)
{
  sos_sweep(f, [](int& x, int& y) { x -= y; });
}
#endif
