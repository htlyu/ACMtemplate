#ifndef ACM_LINEAR_ALGEBRA_SOLUTION
#define ACM_LINEAR_ALGEBRA_SOLUTION
// 无解时 x 为空。有解时给出令自由变量为零的一组解，x[0] 占位。
template <class T> struct LinearSolution {
    int rank;
    optional<vector<T>> x;
    bool unique() const { return x && rank == ssize(*x) - 1; }
};
#endif
