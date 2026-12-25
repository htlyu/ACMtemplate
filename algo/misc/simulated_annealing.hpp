#ifndef ACM_MISC_SIMULATED_ANNEALING
#define ACM_MISC_SIMULATED_ANNEALING
// 模拟退火：反复随机小改方案，找代价尽量小的方案。
struct SimulatedAnnealing
{
  // s 决定以后所有的随机数，不能是 0。t 是当前温度。
  u64 s;
  double t = 1;
  explicit SimulatedAnnealing(u64 seed) : s((seed + 1) * 0x9e3779b97f4a7c15) {}
  // 64 个随机的二进制位。最后的乘法不能省，否则前后两个数有关联。
  u64 next()
  {
    s ^= s << 7;
    s ^= s >> 9;
    return s * 0x9e3779b97f4a7c15;
  }
  // 0 到 n-1 的随机整数，用高 32 位按比例缩小，比取余数快。
  int below(int n) { return (next() >> 32) * n >> 32; }
  // 0 到 1 的随机小数，取不到 1。
  double real() { return (next() >> 11) * 0x1p-53; }
  // 代价会增加 d，要不要改。变好一定改，变坏时温度越高越愿意改。
  bool accept(double d) { return d <= 0 || real() < exp(-d / t); }
  // 调用 step 共 steps 次，温度从 hot 起，每次乘同一个数，降到 cold。
  void run(double hot, double cold, int steps, auto step)
  {
    double k = pow(cold / hot, 1.0 / steps);
    for (t = hot; steps--; t *= k) step();
  }
};
#endif
