#ifndef ACM_MISC_INVERSIONS
#define ACM_MISC_INVERSIONS
// 归并排序求逆序对（前面的数严格大于后面的数）的个数，并把 a 排成升序。
inline int count_inversions(vector<int>& a)
{
  int n = ssize(a) - 1;
  // b 是合并时暂存左半段的临时数组。
  vector<int> b(n + 1);
  // 把 a[l..r] 排成升序，返回这一段内部的逆序对个数。
  auto merge_sort = [&](auto&& self, int l, int r) -> int
  {
    if (l >= r) return 0;
    int mid = (l + r) / 2;
    int ans = self(self, l, mid) + self(self, mid + 1, r);
    // 左半的最大值不超过右半的最小值，整段已经有序，不用合并。
    if (a[mid] <= a[mid + 1]) return ans;
    copy(a.begin() + l, a.begin() + mid + 1, b.begin() + l);
    // i 指向左半，j 指向右半，每次把较小的放到 a[k]，相等时先放左边的。
    int i = l, j = mid + 1, k = l;
    while (i <= mid && j <= r)
    {
      if (b[i] <= a[j]) a[k++] = b[i++];
      else
      {
        // 左半还没放的数都在 a[j] 前面又比它大。换题改这里：怎么计数。
        ans += mid - i + 1;
        a[k++] = a[j++];
      }
    }
    // 右半剩下的本来就在原位，只需放完左半剩下的。
    while (i <= mid) a[k++] = b[i++];
    return ans;
  };
  return merge_sort(merge_sort, 1, n);
}
#endif
