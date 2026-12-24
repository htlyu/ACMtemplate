#ifndef ACM_GRAPH_MIN_PLUS_ROW
#define ACM_GRAPH_MIN_PLUS_ROW
inline void min_plus_row(vector<int>& a, const vector<int>& b, int x) {
    if (x == LLONG_MAX) return;
    if (x >= 0) {
        int cap = LLONG_MAX - x;
        for (int j = 1; j < ssize(b); ++j) a[j] = min(a[j], x + min(cap, b[j]));
    } else {
        int low = LLONG_MIN - x;
        for (int j = 1; j < ssize(b); ++j)
            if (b[j] != LLONG_MAX) {
                if (b[j] < low) throw overflow_error("min-plus");
                a[j] = min(a[j], x + b[j]);
            }
    }
}
#endif
