#ifndef ACM_DATA_STRUCTURE_ERASABLE_HEAP
#define ACM_DATA_STRUCTURE_ERASABLE_HEAP
// 可以删除任意指定值的大根堆。
struct ErasableHeap
{
  // a 放加入的数，b 放已要求删除、但还留在 a 里的数。
  // 换题改这里：要最小值，就把两个堆都换成带 greater 的小根堆。
  priority_queue<int> a, b;
  void push(int x)
  {
    // b 的堆顶是 x，说明 a 里多留着一个 x。
    // 销掉这笔账，就等于放入了 x。
    if (!b.empty() && b.top() == x) b.pop();
    else a.push(x);
  }
  // x 必须在堆里。不在堆顶时先记账，以后再删。
  void erase(int x)
  {
    if (a.top() == x) a.pop();
    else b.push(x);
  }
  int size() const { return a.size() - b.size(); }
  // 两个堆顶相同，说明这个最大值早该删掉，一起弹出。
  optional<int> top()
  {
    while (!b.empty() && a.top() == b.top())
    {
      a.pop();
      b.pop();
    }
    if (a.empty()) return nullopt;
    return a.top();
  }
  optional<int> pop()
  {
    auto x = top();
    if (x) a.pop();
    return x;
  }
};
#endif
