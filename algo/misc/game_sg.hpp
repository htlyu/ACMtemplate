#ifndef ACM_MISC_GAME_SG
#define ACM_MISC_GAME_SG
// 一堆石子每次能拿 moves 里的个数，求 0 到 n 个石子的 SG 值。
inline vector<int> sg_table(int n, const vector<int>& moves)
{
  // seen[k] = i：i 个石子走一步能到 SG 值 k。存 i 就不用每次清空。
  vector<int> sg(n + 1), seen(n + 2);
  for (int i = 1; i <= n; ++i)
  {
    // 换题改这里：枚举走一步能到的局面，标记它的 SG 值。
    for (int x : moves)
      if (x <= i) seen[sg[i - x]] = i;
    // sg[i] 是没被标记的最小非负整数（mex）。
    while (seen[sg[i]] == i) ++sg[i];
  }
  return sg;
}
#endif
