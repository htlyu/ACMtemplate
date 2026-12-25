#ifndef ACM_LINEAR_ALGEBRA_SOLUTION
#define ACM_LINEAR_ALGEBRA_SOLUTION
// 线性方程组的求解结果，gauss、gauss_mod 和 xor_gauss 都返回它。
template <class T> struct LinearSolution
{
  // 秩：真正有用、不能由别的方程推出的方程个数（只看系数）。
  int rank;
  // 无解时为空。有解时从 x[1] 起存一组解，能随便取的都取 0。
  optional<vector<T>> x;
  bool unique() const { return x && rank == ssize(*x) - 1; }
};
#endif
