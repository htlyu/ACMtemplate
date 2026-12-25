#ifndef ACM_MISC_DATE_WEEKDAY
#define ACM_MISC_DATE_WEEKDAY
// 日期变成天数：公元 1 年 1 月 1 日是第 1 天，之后每天加 1。
inline int date_to_day(int y, int m, int d)
{
  // 把 1、2 月当成上一年的 13、14 月，闰日就落在一年的最后一天。
  if (m < 3) --y, m += 12;
  // days 是 y 年 3 月 1 日之前的总天数，再补上 3 月到上个月的天数。
  int days = 365 * y + y / 4 - y / 100 + y / 400 - 306;
  return days + (153 * m - 457) / 5 + d;
}
// 天数变回日期，返回 {年, 月, 日}。
inline array<int, 3> day_to_date(int n)
{
  // 改成从 0 年 3 月 1 日数起。c 是整百年数，y 是余下的整年数。
  n += 305;
  int c = (4 * n + 3) / 146097;
  n -= 146097 * c / 4;
  int y = (4 * n + 3) / 1461;
  n -= 1461 * y / 4;
  // m 是 3 月之后又过了几个月，每 5 个月 153 天。m 到 10 就是下一年 1 月。
  int m = (5 * n + 2) / 153, d = n - (153 * m + 2) / 5 + 1;
  return {100 * c + y + m / 10, m < 10 ? m + 3 : m - 9, d};
}
// 星期几：0 是星期日，1 到 6 是星期一到星期六。
inline int date_weekday(int y, int m, int d)
{
  return date_to_day(y, m, d) % 7;
}
#endif
