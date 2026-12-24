#ifndef ACM_TREE_CARTESIAN_TREE
#define ACM_TREE_CARTESIAN_TREE
struct CartesianTree {
    int root = 0;
    vector<int> left, right;
    explicit CartesianTree(const vector<int>& a) : left(a.size()), right(a.size()) {
        // 栈中的 right 暂存前驱，弹出时接回真正的右儿子。
        auto pop = [&](int p, int& child) {
            return exchange(right[p], exchange(child, p));
        };
        for (int i = 1; i < ssize(a); ++i) {
            int p = i - 1;
            while (p && a[p] < a[i]) p = pop(p, left[i]);
            right[i] = p;
        }
        for (int p = ssize(a) - 1; p > 0;) p = pop(p, root);
    }
};
#endif
