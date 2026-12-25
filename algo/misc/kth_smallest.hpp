#ifndef ACM_MISC_KTH_SMALLEST
#define ACM_MISC_KTH_SMALLEST
// 快速选择：求 a[l..r] 里第 k 小的数，会打乱这一段的顺序。
inline optional<int> kth_smallest(vector<int>& a, int l, int r, int k)
{
  if (k < 1 || k > r - l + 1) return nullopt;
  static mt19937_64 rng(712);
  // 排好序后答案应在位置 pos。下面不断缩小 [l, r]，pos 始终在里面。
  int pos = l + k - 1;
  while (true)
  {
    // 随机选一个数 x 当分界，小的换到左边，大的换到右边。
    int x = a[l + rng() % (r - l + 1)], i = l, j = r;
    while (i <= j)
    {
      // 换题改这里：按别的规则比大小。
      while (a[i] < x) i++;
      while (a[j] > x) j--;
      if (i <= j) swap(a[i], a[j]), i++, j--;
    }
    // 现在 a[l..j] 都不大于 x，a[i..r] 都不小于 x，夹在中间的等于 x。
    if (pos <= j) r = j;
    else if (pos >= i) l = i;
    else return a[pos];
  }
}
#endif
