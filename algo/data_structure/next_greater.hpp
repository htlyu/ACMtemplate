#ifndef ACM_DATA_STRUCTURE_NEXT_GREATER
#define ACM_DATA_STRUCTURE_NEXT_GREATER
vector<int> next_greater(const vector<int>& a) {
    vector<int> p(a.size());
    for (int i = ssize(a) - 2; i > 0; --i) {
        int j = i + 1;
        while (j && a[j] <= a[i]) j = p[j];
        p[i] = j;
    }
    return p;
}
#endif
