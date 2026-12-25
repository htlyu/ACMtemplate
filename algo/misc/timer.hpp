#ifndef ACM_MISC_TIMER
#define ACM_MISC_TIMER
// 计时器：建立时开始计时。
struct Timer
{
  // steady_clock 只会往前走，不受修改系统时间的影响。
  using Clock = chrono::steady_clock;
  Clock::time_point start = Clock::now();
  // 已经过去多少秒。
  double seconds() const
  {
    return chrono::duration<double>(Clock::now() - start).count();
  }
  bool expired(double limit) const { return seconds() >= limit; }
};
#endif
