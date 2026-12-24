#ifndef ACM_DATA_STRUCTURE_ERASABLE_HEAP
#define ACM_DATA_STRUCTURE_ERASABLE_HEAP
struct ErasableHeap {
    priority_queue<int> a, b;
    void push(int x) {
        if (!b.empty() && b.top() == x)
            b.pop();
        else
            a.push(x);
    }
    void erase(int x) {
        if (a.top() == x)
            a.pop();
        else
            b.push(x);
    }
    int size() const { return a.size() - b.size(); }
    optional<int> top() {
        while (!b.empty() && a.top() == b.top()) a.pop(), b.pop();
        if (a.empty()) return nullopt;
        return a.top();
    }
    optional<int> pop() {
        auto x = top();
        if (x) a.pop();
        return x;
    }
};
#endif
